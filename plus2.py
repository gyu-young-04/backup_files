# integrated_streamlit_app.py
# 통합 Streamlit 앱: 베이지안 시장 불확실성 + 재무/퍼지/전문가 시스템 + Gemini 뉴스

# 필요한 라이브러리 전체 임포트
import os
import numpy as np
import skfuzzy as fuzz
from skfuzzy import control as ctrl

import streamlit as st # 웹 앱 개발에 이용하는 라이브러리
import pandas as pd # 데이터처리
import requests # 웹 요청
from bs4 import BeautifulSoup # 웹 스크래핑
import re # 정규 표현식
import datetime # 날짜 처리를 위한 라이브러리
import altair as alt # 차트 시각화

# Gemini 및 GNews
from gnews import GNews
from google import genai
from typing import List, Dict

# Bayesian 네트워크 관련
import yfinance as yf
from pgmpy.models import DiscreteBayesianNetwork
from pgmpy.estimators import BayesianEstimator
from pgmpy.inference import VariableElimination
import plotly.graph_objects as go

# dotenv (선택적 .env 사용 지원)
try:
    from dotenv import load_dotenv
    load_dotenv()
except Exception:
    pass

# -----------------------
# I. 퍼지 논리 시스템 정의
# -----------------------
news_sentiment = ctrl.Antecedent(np.arange(-100, 101, 1), 'news_sentiment')
investor_sentiment = ctrl.Antecedent(np.arange(0, 101, 1), 'investor_sentiment')
recommendation = ctrl.Consequent(np.arange(-100, 101, 1), 'recommendation')

news_sentiment['negative'] = fuzz.trapmf(news_sentiment.universe, [-100, -100, -40, 0])
news_sentiment['neutral'] = fuzz.trimf(news_sentiment.universe, [-20, 0, 20])
news_sentiment['positive'] = fuzz.trapmf(news_sentiment.universe, [0, 40, 100, 100])
investor_sentiment['low'] = fuzz.trapmf(investor_sentiment.universe, [0, 0, 25, 40])
investor_sentiment['medium'] = fuzz.trimf(investor_sentiment.universe, [30, 50, 70])
investor_sentiment['high'] = fuzz.trapmf(investor_sentiment.universe, [60, 75, 100, 100])
recommendation['strong_sell'] = fuzz.trapmf(recommendation.universe, [-100, -100, -70, -40])
recommendation['sell'] = fuzz.trimf(recommendation.universe, [-60, -30, 0])
recommendation['hold'] = fuzz.trimf(recommendation.universe, [-20, 0, 20])
recommendation['buy'] = fuzz.trimf(recommendation.universe, [0, 30, 60])
recommendation['strong_buy'] = fuzz.trapmf(recommendation.universe, [40, 70, 100, 100])

# 규칙 정의
def get_rules_by_style(style):
    rules = []
    rule1 = ctrl.Rule(news_sentiment['positive'] & investor_sentiment['high'], recommendation['buy'])
    rule2 = ctrl.Rule(news_sentiment['positive'] & investor_sentiment['medium'], recommendation['strong_buy'])
    rule3 = ctrl.Rule(news_sentiment['positive'] & investor_sentiment['low'], recommendation['strong_buy'])
    rule4 = ctrl.Rule(news_sentiment['negative'], recommendation['sell'])

    if style == '단기':
        rule5 = ctrl.Rule(news_sentiment['negative'] | investor_sentiment['high'], recommendation['strong_sell'])
        rule6 = ctrl.Rule(investor_sentiment['low'], recommendation['hold'])
        rules.extend([rule1, rule2, rule3, rule4, rule5, rule6])
    elif style == '중기':
        rule5 = ctrl.Rule(news_sentiment['negative'] & investor_sentiment['high'], recommendation['strong_sell'])
        rule6 = ctrl.Rule(investor_sentiment['low'], recommendation['buy'])
        rules.extend([rule1, rule2, rule3, rule4, rule5, rule6])
    else:
        rule5 = ctrl.Rule(news_sentiment['negative'] & investor_sentiment['high'], recommendation['hold'])
        rule6 = ctrl.Rule(investor_sentiment['low'], recommendation['strong_buy'])
        rules.extend([rule1, rule2, rule3, rule4, rule5, rule6])

    rule_neutral_hold = ctrl.Rule(news_sentiment['neutral'], recommendation['hold'])
    rules.append(rule_neutral_hold)
    return rules


def run_fuzzy_simulation(style, news_score, investor_score):
    rules = get_rules_by_style(style)
    reco_ctrl = ctrl.ControlSystem(rules)
    reco_simulation = ctrl.ControlSystemSimulation(reco_ctrl)
    try:
        reco_simulation.input['news_sentiment'] = news_score
        reco_simulation.input['investor_sentiment'] = investor_score
    except ValueError as e:
        return 0, 0, f"입력 오류: {e}"
    try:
        reco_simulation.compute()
    except Exception as e:
        return 0, 0, f"계산 오류: {e}"
    final_score = reco_simulation.output['recommendation']
    if final_score > 0:
        buy_percentage = round(final_score, 2)
        sell_percentage = 0
    else:
        buy_percentage = 0
        sell_percentage = round(abs(final_score), 2)
    return buy_percentage, sell_percentage, None

# -----------------------
# II. 전문가 시스템 지식베이스
# -----------------------
WEIGHTS = {
    'PER': (0.03, 0.1), '매출액 증가율': (0.05, 0.15),
    '영업이익 증가율': (0.05, 0.15), '영업이익률': (0.15, 0.1),
    '매출총이익률': (0.1, 0.1), '부채비율': (0.15, 0.05),      
    '유동비율': (0.1, 0.05), 'PBR': (0.02, 0.1),
    'ROE': (0.2, 0.15), 'OCF/순이익': (0.15, 0.05)
}

SCORE_CRITERIA = {
    '매출액 증가율': (20, 10, 5, 0), '영업이익 증가율': (25, 10, 0, -10),
    '영업이익률': (15, 10, 5, 0), '매출총이익률': (40, 30, 20, 10),      
    '유동비율': (200, 150, 100, 80), 'ROE': (20, 15, 10, 5),      
    'OCF/순이익': (1.5, 1.2, 0.8, 0.5), 'PER': (8, 13, 19, 25),      
    'PBR': (0.7, 1.1, 1.6, 2.0), '부채비율': (50, 100, 150, 200)
}

SCORE_POINTS = {
    '매출액 증가율': (10, 8, 6, 4), '영업이익 증가율': (10, 8, 5, 0),
    '영업이익률': (10, 8, 5, 2), '매출총이익률': (10, 8, 5, 3),
    '유동비율': (10, 8, 5, 3), 'ROE': (10, 8, 6, 4),
    'OCF/순이익': (10, 8, 6, 4), 'PER': (10, 8, 5, 3),
    'PBR': (10, 8, 5, 3), '부채비율': (10, 8, 6, 3),
}


def apply_scoring_rules(value, criterion, points, reverse=False):
    if len(criterion) != 4 or len(points) != 4:
        return 0
    c4, c3, c2, c1 = criterion
    p4, p3, p2, p1 = points
    try:
        if not reverse:
            if value > c4: return p4
            elif value > c3: return p3
            elif value > c2: return p2
            elif value > c1: return p1
            else: return 0
        else:
            if value <= c4: return p4
            elif value <= c3: return p3
            elif value <= c2: return p2
            elif value <= c1: return p1
            else: return 0
    except Exception:
        return 0

# -----------------------
# III. 데이터 로딩 및 웹 스크래핑
# -----------------------
@st.cache_data
def load_data(file_name="samsung_group_financials_2023_2024.csv"):
    try:
        df = pd.read_csv(file_name, encoding='cp949')
    except Exception:
        try:
            df = pd.read_csv(file_name, encoding='utf-8')
        except Exception as e_final:
            st.error(f"데이터 로딩 중 오류 발생: 파일을 cp949와 utf-8로 읽을 수 없습니다. ({e_final})")
            return None
    if '기업명' in df.columns:
        df['기업코드'] = df['기업명'].str.extract(r'\((.*?)\)').fillna('Unknown')
        df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0])
        df = df.set_index('기업명')
    return df


def get_current_price_naver_by_code(stock_code):
    if stock_code == 'Unknown':
        return "코드 없음"
    try:
        url = f"https://finance.naver.com/item/main.naver?code={stock_code}"
        headers = {'User-Agent': 'Mozilla/5.0'}
        response = requests.get(url, headers=headers, timeout=5)
        response.raise_for_status()
        soup = BeautifulSoup(response.text, 'html.parser')
        price_element = soup.select_one('#chart_area > div.rate_info > div > p.no_today > em > span.blind')
        if price_element:
            price_text = price_element.text.strip().replace(',', '')
            if price_text.isdigit():
                return f"{int(price_text):,}원"
        return "스크래핑 실패/정보 없음"
    except requests.exceptions.RequestException:
        return "네트워크 오류/스크래핑 제한"
    except Exception:
        return "스크래핑 중 예상치 못한 오류"

@st.cache_data
def get_historical_prices_naver_by_code(stock_code, pages=3):
    if stock_code == 'Unknown':
        return pd.DataFrame()
    all_data = []
    headers = {'User-Agent': 'Mozilla/5.0'}
    try:
        for page in range(1, pages + 1):
            url = f"https://finance.naver.com/item/sise_day.naver?code={stock_code}&page={page}"
            response = requests.get(url, headers=headers, timeout=5)
            response.raise_for_status()
            soup = BeautifulSoup(response.text, 'html.parser')
            rows = soup.select('table.type2 tr')
            for row in rows:
                cols = row.find_all('td')
                if len(cols) == 7:
                    date_text = cols[0].text.strip()
                    price_text = cols[1].text.strip().replace(',', '')
                    if date_text and date_text != '날짜' and price_text.isdigit():
                        try:
                            date = datetime.datetime.strptime(date_text, '%Y.%m.%d').date()
                        except ValueError:
                            date = datetime.date.today()
                        price = int(price_text)
                        all_data.append({'날짜': date, '종가': price})
        if not all_data:
            return pd.DataFrame()
        df_history = pd.DataFrame(all_data).set_index('날짜')
        df_history = df_history[~df_history.index.duplicated(keep='first')]
        df_history = df_history.sort_index(ascending=True)
        return df_history.tail(30)
    except requests.exceptions.RequestException:
        return pd.DataFrame()
    except Exception:
        return pd.DataFrame()

# -----------------------
# V. Gemini 실시간 뉴스 분석
# -----------------------
@st.cache_data(ttl=3600)
def get_gemini_analysis(stock_name: str, _client, num_articles: int = 4):
    client = _client
    if client is None:
        return "Gemini API 클라이언트가 초기화되지 않아 분석할 수 없습니다. (API 키 오류)", None
    search_query = f"{stock_name} 주식 뉴스"
    google_news = GNews(language='ko', country='KR', max_results=num_articles)
    try:
        articles = google_news.get_news(search_query)
    except Exception as e:
        return f"뉴스 수집 오류: {e}", None
    if not articles:
        return f"'{stock_name}' 관련 최신 뉴스를 찾을 수 없습니다.", None
    news_compilation: List[str] = []
    for i, article in enumerate(articles):
        news_item = (
            f"--- 기사 {i+1} ---\n"
            f"제목: {article.get('title', '제목 없음')}\n"
            f"출처: {article.get('publisher', '출처 미상')}\n"
            f"요약: {article.get('description', '요약 없음')}\n"
        )
        news_compilation.append(news_item)
    combined_news_text = "\n\n".join(news_compilation)
    prompt = f"""
    당신은 전문 금융 분석가입니다. 다음은 '{stock_name}' 종목의 최신 뉴스 헤드라인과 요약입니다.
    이 정보를 분석하여 투자자에게 제공할 '현재 상황 설명'을 한국어로 작성해 주세요.
    결과에는 시장 영향 요인, 단기적인 예측을 포함하여 Markdown 형식으로 요약해 주세요.

    --- 수집된 뉴스 데이터 ---
    {combined_news_text}
    ---
    """
    try:
        response = client.models.generate_content(
            model='gemini-2.5-flash',
            contents=prompt
        )
        return response.text, combined_news_text
    except Exception as e:
        return f"Gemini API 호출 중 오류가 발생했습니다: {e}", None

# -----------------------
# VI. 차트/종합 분석 도우미 함수
# -----------------------
def analyze_chart_suitability(history_df, current_price):
    if history_df.empty or current_price == 0:
        return "데이터가 부족하여 기술적 분석을 수행할 수 없습니다.", "gray", 0, 0, 0
    start_price = history_df['종가'].iloc[0]
    end_price = current_price
    if start_price == 0:
        return "가격 데이터에 오류가 있어 분석을 수행할 수 없습니다.", "#ff6347", 0, 0, 0
    percent_change = ((end_price - start_price) / start_price) * 100
    mean_price = history_df['종가'].mean()
    max_price = history_df['종가'].max()
    min_price = history_df['종가'].min()
    analysis_text = []
    if percent_change > 5:
        trend = "강한 상승 추세"
        analysis_text.append(f"최근 30일간 {percent_change:.2f}%의 **강한 상승 추세**를 보이고 있습니다.")
    elif percent_change > 0:
        trend = "완만한 상승 추세"
        analysis_text.append(f"최근 30일간 {percent_change:.2f}%의 **완만한 상승 추세**입니다.")
    elif percent_change < -5:
        trend = "강한 하락 추세"
        analysis_text.append(f"최근 30일간 {abs(percent_change):.2f}%의 **강한 하락 추세**에 있습니다.")
    else:
        trend = "횡보/중립 추세"
        analysis_text.append("최근 30일간 주가가 **중립적인 횡보세**를 유지하고 있습니다.")
    action = "관망/보류"
    action_color = "#4682b4"
    if current_price > mean_price * 1.05 and trend in ["강한 상승 추세", "완만한 상승 추세"]:
        action = "부분 매도 또는 관망"
        action_color = "#ff6347"
        analysis_text.append(f"현재 가격({current_price:,}원)은 30일 평균({mean_price:,.0f}원) 대비 **높은 수준**입니다. 단기 과열에 대한 관망이 필요합니다.")
    elif current_price < mean_price * 0.95 and trend in ["강한 상승 추세", "완만한 상승 추세"]:
        action = "적극 매수 고려"
        action_color = "#3cb371"
        analysis_text.append(f"현재 가격({current_price:,}원)이 30일 평균({mean_price:,.0f}원) 대비 **저평가 국면**입니다. 상승 추세 내 눌림목으로 판단됩니다.")
    elif trend == "강한 하락 추세":
        action = "추세 반전 관망"
        action_color = "#ffb84d"
        analysis_text.append("하락 추세가 강합니다. 확실한 **추세 반전 시그널**을 확인한 후 매수를 고려하는 것이 안전합니다.")
    elif trend == "횡보/중립 추세":
        if current_price < min_price * 1.01:
            action = "매수 고려 (저점 매수)"
            action_color = "#ffb84d"
            analysis_text.append(f"주가가 **30일 최저점({min_price:,}원) 근처**에 있으나, 추세의 힘이 약하므로 분할 매수를 추천합니다.")
        else:
            action = "관망/보류"
            action_color = "#4682b4"
            analysis_text.append("현재 **뚜렷한 매수 시그널이 약하며**, 확실한 추세 형성까지 관망하는 것이 좋습니다.")
    else:
        action = "분할 매수 고려"
        action_color = "#1e90ff"
        analysis_text.append("주가가 평균치에 근접해 있으며, 재무 펀더멘털이 강하므로 **분할 매수를 고려**해볼 수 있습니다.")
    final_text = f"**최종 매수 의견: {action}**\n\n- 추세 분석: {analysis_text[0]}\n- 현재 가격 위치: {analysis_text[1]}"
    return final_text, action_color, max_price, min_price, mean_price


def get_comprehensive_buy_grounds(financial_score, buy_p, sell_p, chart_analysis_text):
    grounds = []
    if financial_score >= 8:
        grounds.append(f"**펀더멘털 (재무 안정성):** 최종 재무 점수가 **{financial_score:.2f}점**으로 탁월합니다. 장기 투자 관점에서 **강력한 안전 마진**을 제공합니다.")
    elif financial_score >= 6:
        grounds.append(f"**펀더멘털 (재무 건전성):** 재무 점수가 **{financial_score:.2f}점**으로 양호합니다. 투자 성향에 적합한 **안정적인 성장 기반**을 갖추고 있습니다.")
    else:
        grounds.append(f"**펀더멘털 (재무 주의):** 재무 점수가 **{financial_score:.2f}점**으로 보통 이하입니다. **재무적 리스크 관리**가 필수적입니다.")
    fuzzy_diff = buy_p - sell_p
    if fuzzy_diff > 30:
        grounds.append(f"**시장 심리 (단기 모멘텀):** 퍼지 추천 강도가 **매수 {buy_p}%**로 매우 높습니다. **긍정적인 모멘텀**을 형성하고 있음을 시사합니다.")
    elif fuzzy_diff >= 10:
        grounds.append(f"**시장 심리 (모멘텀):** 퍼지 추천 강도가 **매수 {buy_p}%**로 양호합니다. 시장 심리가 **매수 우위**를 점하고 있습니다.")
    elif fuzzy_diff < -10:
        grounds.append(f"**시장 심리 (리스크):** 퍼지 추천 강도가 **매도 {sell_p}%**로 부정적입니다. 시장 심리가 **경계 국면**이므로 신중해야 합니다.")
    else:
        grounds.append(f"**시장 심리 (중립):** 퍼지 추천 강도가 중립에 가깝습니다. **뚜렷한 시장 심리 영향은 없으며**, 재무 및 기술적 분석에 의존해야 합니다.")
    if "눌림목" in chart_analysis_text:
        grounds.append("**기술적 타이밍 (매수 기회):** 상승 추세 내에서 **30일 평균 대비 저평가 눌림목 국면**에 있습니다. 위험도가 낮은 매수 진입 기회를 제공합니다.")
    elif "강한 하락 추세" in chart_analysis_text:
        grounds.append("**기술적 타이밍 (위험):** 현재 **강한 하락 추세**에 있습니다. 확실한 **추세 반전 시그널**을 확인한 후 매수를 고려하는 것이 안전합니다.")
    elif "강한 상승 추세" in chart_analysis_text and "높은 수준" in chart_analysis_text:
        grounds.append("**기술적 타이밍 (과열 경고):** 주가가 **단기적으로 고평가**에 있습니다. 신규 매수는 분할 접근하거나 관망이 필요합니다.")
    elif "횡보세" in chart_analysis_text and "최저점" in chart_analysis_text:
        grounds.append("**기술적 타이밍 (횡보/저점):** 주가가 **30일 최저점 근처**에서 횡보하고 있습니다. 저점 분할 매수를 고려할 수 있습니다.")
    else:
        grounds.append("**기술적 타이밍 (중립):** 뚜렷한 매수/매도 타이밍 신호가 약하며, 신중히 접근해야 합니다.")
    if financial_score >= 8 and fuzzy_diff > 10 and ("눌림목" in chart_analysis_text or "횡보/저점" in chart_analysis_text):
        final_opinion = "강력 매수 (탁월한 펀더멘털 + 우호적 시장 심리 + 매수 타이밍 확보)"
    elif financial_score >= 6 and fuzzy_diff > 0:
        final_opinion = "분할 매수 고려 (건전한 펀더멘털 기반 + 시장 심리 우위)"
    elif financial_score < 6 and fuzzy_diff < -10:
        final_opinion = "매도 또는 전량 관망 (재무/시장 심리 모두 부정적)"
    else:
        final_opinion = "관망/보류 (복합적인 신호, 리스크 관리 우선)"
    return grounds, final_opinion


def enhance_final_opinion(opinion):
    opinion = opinion.replace("강력 매수", "<b style='color: #d90429;'>강력 매수</b>")
    opinion = opinion.replace("분할 매수 고려", "<b style='color: #2a9d8f;'>분할 매수 고려</b>")
    opinion = opinion.replace("매도 또는 전량 관망", "<b style='color: #f77f00;'>매도 또는 전량 관망</b>")
    opinion = opinion.replace("관망/보류", "<b style='color: #0077b6;'>관망/보류</b>")
    return f"<span style='font-size: 28px;'>🔥 종합 최종 의견: {opinion}</span>"

# -----------------------
# VII. 통합 출력 함수 (종목 분석)
# -----------------------
def render_stock_analysis(
    company_name,
    financial_score,
    stock_code,
    invest_type,
    fuzzy_style,
    news_score,
    investor_score,
    company_data,
    weights,
    gemini_client,
    is_best_stock=False
):
    icon = '🥇' if is_best_stock else '📋'
    header_markdown = f"### {icon} **<span style='color:#28a745;'>{company_name}</span>** 통합 분석 상세"
    st.markdown(header_markdown, unsafe_allow_html=True)
    current_price_str = get_current_price_naver_by_code(stock_code)
    st.markdown(f"**재무 점수:** {financial_score:.2f}점 | **현재 주가:** **<span style='color:#1e90ff;'>{current_price_str}</span>**", unsafe_allow_html=True)
    st.markdown("---")
    st.markdown("##### 📰 **Gemini AI 기반 실시간 뉴스 요약 및 시장 영향 분석**")
    gemini_analysis, collected_news_text = get_gemini_analysis(company_name, gemini_client)
    if isinstance(gemini_analysis, str) and gemini_analysis.startswith("Gemini API 클라이언트가"):
        st.error(gemini_analysis)
    elif isinstance(gemini_analysis, str) and (gemini_analysis.startswith("뉴스 수집 오류") or gemini_analysis.startswith("Gemini API 호출 중 오류")):
        st.error(gemini_analysis)
    else:
        st.markdown(gemini_analysis)
        with st.expander("수집된 뉴스 헤드라인 보기"):
            st.code(collected_news_text, language='text')
    st.markdown("---")
    buy_p, sell_p, error = run_fuzzy_simulation(fuzzy_style, news_score, investor_score)
    fuzzy_score_100 = buy_p - sell_p if not error else 0
    current_price_numeric = 0
    has_price_targets = False
    try:
        current_price_numeric = int(current_price_str.replace('원', '').replace(',', '').strip())
    except Exception:
        current_price_numeric = 0
    try:
        if current_price_numeric:
            target_price, stop_loss_price, target_margin, sl_margin = calculate_price_targets(current_price_numeric, financial_score, fuzzy_score_100)
            has_price_targets = True
    except Exception:
        has_price_targets = False
    col_target, col_sl, col_fuzzy = st.columns(3)
    with col_fuzzy:
        if error:
            st.error(f"퍼지 분석 실패: {error}")
        else:
            if buy_p > 0: st.metric(f"📢 시장 심리 추천", f"매수 {buy_p}%")
            elif sell_p > 0: st.metric(f"📢 시장 심리 추천", f"매도 {sell_p}%")
            else: st.metric(f"📢 시장 심리 추천", "보류/중립")
    if has_price_targets:
        with col_target:
            st.metric("🎯 목표가", f"{target_price:,}원", f"+{target_margin:.2f}%")
        with col_sl:
            st.metric("🛑 손절가", f"{stop_loss_price:,}원", f"-{sl_margin:.2f}%")
    else:
        with col_target:
            st.warning("주가 정보 미흡으로 목표가/손절가 계산 불가")
    st.markdown("---")
    st.markdown("##### 🔍 **10가지 핵심 재무 지표 및 투자 성향별 점수** (10점 만점)")
    scores_detail_list = []
    for indicator, weight in weights.items():
        value = company_data.get(indicator, 'N/A')
        is_reverse = indicator in ['PER', 'PBR', '부채비율']
        if isinstance(value, (int, float)):
            score = apply_scoring_rules(value, SCORE_CRITERIA.get(indicator), SCORE_POINTS.get(indicator), is_reverse)
            score_display = f"{score:.1f}점"
        else:
            score_display = "데이터 없음"
        scores_detail_list.append({'재무 지표': indicator, '현재 값': f"{value:,.2f}" if isinstance(value, (int, float)) else value, '투자 성향 점수': score_display, '성향 가중치': f"{weights[indicator]*100:.0f}%"})
    st.dataframe(pd.DataFrame(scores_detail_list), use_container_width=True, hide_index=True)
    st.markdown("---")
    st.markdown("##### 📈 주가 동향 및 매수 적절성 평가")
    history_df = get_historical_prices_naver_by_code(stock_code, pages=3)
    chart_analysis_text, recommendation_color, max_price, min_price, mean_price = analyze_chart_suitability(history_df, current_price_numeric)
    grounds_list, final_opinion = get_comprehensive_buy_grounds(financial_score, buy_p, sell_p, chart_analysis_text)
    enhanced_opinion_html = enhance_final_opinion(final_opinion)
    st.markdown(f"<div style='padding: 20px; border-radius: 10px; background-color: #f0f2f6; border: 3px solid {recommendation_color};'>", unsafe_allow_html=True)
    st.markdown(enhanced_opinion_html, unsafe_allow_html=True)
    st.markdown("</div>", unsafe_allow_html=True)
    st.markdown("##### 📌 세부 근거 (3가지 통합 관점):")
    for ground in grounds_list:
        st.markdown(f"- {ground}")
    st.markdown("---")
    st.markdown("##### 🗓️ 최근 30 거래일 실제 주가 동향")
    if not history_df.empty:
        df_to_plot_reset = history_df.reset_index()
        if df_to_plot_reset['종가'].iloc[0] != 0:
            start_price = df_to_plot_reset['종가'].iloc[0]
            end_price = df_to_plot_reset['종가'].iloc[-1]
            price_diff = end_price - start_price
            percent_change = (price_diff / start_price) * 100
            st.metric(label=f"💰 최근 1달 가격 변동률 ({df_to_plot_reset['날짜'].iloc[0]} 대비)", value=f"{end_price:,}원", delta=f"{percent_change:+.2f}% ({price_diff:+,}원)")
        min_date = df_to_plot_reset['날짜'].min()
        max_date = df_to_plot_reset['날짜'].max()
        line_chart = alt.Chart(df_to_plot_reset).mark_line().encode(x=alt.X('날짜', axis=alt.Axis(format='%Y.%m.%d')), y=alt.Y('종가'))
        st.altair_chart(line_chart, use_container_width=True)
    else:
        st.warning(f"**{company_name}**의 종목 코드가 없어 주가 동향 차트를 표시할 수 없습니다.")
    st.markdown("---")

# -----------------------
# VIII. 베이지안 네트워크 관련 함수
# -----------------------
@st.cache_data(ttl=3600)
def get_market_data():
    data = {}
    try:
        fx = yf.Ticker("USDKRW=X").history(period="1d")
        data["USD_KRW"] = round(fx["Close"].iloc[-1], 2)
    except Exception:
        data["USD_KRW"] = 1300
    try:
        dxy = yf.Ticker("DX-Y.NYB").history(period="1d")
        data["DXY"] = round(dxy["Close"].iloc[-1], 2)
    except Exception:
        data["DXY"] = 102
    try:
        vix = yf.Ticker("^VIX").history(period="1d")
        data["VIX"] = round(vix["Close"].iloc[-1], 2)
    except Exception:
        data["VIX"] = 20
    try:
        rate = yf.Ticker("^TNX").history(period="1d")
        data["Interest_Rate"] = round(rate["Close"].iloc[-1] / 10, 2)
    except Exception:
        data["Interest_Rate"] = 3
    data["GDP_Growth"] = 2.1
    return data


def categorize(value, thresholds):
    if value < thresholds[0]:
        return "Low"
    elif value < thresholds[1]:
        return "Medium"
    else:
        return "High"


def build_market_model():
    model = DiscreteBayesianNetwork([
        ("Interest_Rate", "Market_Uncertainty"),
        ("USD_KRW", "Market_Uncertainty"),
        ("DXY", "Market_Uncertainty"),
        ("VIX", "Market_Uncertainty"),
        ("GDP_Growth", "Market_Uncertainty")
    ])
    return model


def generate_sample_market_data(n=2000):
    np.random.seed(0)
    data = pd.DataFrame({
        "Interest_Rate": np.random.choice(["Low", "Medium", "High"], n),
        "USD_KRW": np.random.choice(["Low", "Medium", "High"], n),
        "DXY": np.random.choice(["Low", "Medium", "High"], n),
        "VIX": np.random.choice(["Low", "Medium", "High"], n),
        "GDP_Growth": np.random.choice(["Low", "Medium", "High"], n)
    })
    def uncertainty(row):
        score = 0
        for key in ["Interest_Rate", "USD_KRW", "DXY", "VIX"]:
            score += {"Low": 1, "Medium": 2, "High": 3}[row[key]]
        score -= {"Low": 1, "Medium": 0, "High": 0}[row["GDP_Growth"]]
        if score >= 9:
            return "High"
        elif score >= 6:
            return "Medium"
        else:
            return "Low"
    data["Market_Uncertainty"] = data.apply(uncertainty, axis=1)
    return data

# -----------------------
# IX. Main (Streamlit 페이지 구성)
# -----------------------

def main():
    st.set_page_config(layout="wide")
    st.title("📈 통합 전문가 시스템 기반 기업 분석 + 시장불확실성 예측")
    st.markdown("재무 상태 (가중치 기반)와 시장 심리 (퍼지 논리 기반)를 종합 분석합니다.")
    st.markdown("---")

    # Gemini 클라이언트 초기화: st.secrets -> 환경변수 -> genai 기본
    gemini_client = None
    try:
        api_key = None
        if "GEMINI_API_KEY" in st.secrets:
            api_key = st.secrets["GEMINI_API_KEY"]
        if not api_key:
            api_key = os.environ.get("GEMINI_API_KEY")
        if api_key:
            gemini_client = genai.Client(api_key=api_key)
        else:
            # 시도: 기본 초기화(라이브러리가 env를 읽을 수 있으면 작동)
            gemini_client = genai.Client()
    except Exception as e:
        gemini_client = None
        st.sidebar.error("❌ Gemini API 키를 찾을 수 없습니다. 뉴스 분석 기능이 비활성화됩니다. 환경 변수(GEMINI_API_KEY)를 확인하세요.")

    # --- 시장 불확실성 섹션 ---
    st.header("🌐 글로벌 시장 불확실성 실시간 예측")
    market = get_market_data()
    c1, c2, c3 = st.columns(3)
    c1.metric("💵 환율 (USD/KRW)", f"{market['USD_KRW']}")
    c2.metric("💰 금리 (10Y)", f"{market['Interest_Rate']}%")
    c3.metric("💹 달러 인덱스 (DXY)", f"{market['DXY']}")
    c4, c5 = st.columns(2)
    c4.metric("📉 공포지수 (VIX)", f"{market['VIX']}")
    c5.metric("🌏 GDP 성장률", f"{market['GDP_Growth']}%")

    sample_data = generate_sample_market_data()
    market_model = build_market_model()
    market_model.fit(sample_data, estimator=BayesianEstimator, prior_type='dirichlet', pseudo_counts=1)
    infer_market = VariableElimination(market_model)

    evidence = {
        "Interest_Rate": categorize(market["Interest_Rate"], [3, 5]),
        "USD_KRW": categorize(market["USD_KRW"], [1250, 1350]),
        "DXY": categorize(market["DXY"], [100, 106]),
        "VIX": categorize(market["VIX"], [15, 25]),
        "GDP_Growth": categorize(market["GDP_Growth"], [1.5, 3])
    }
    try:
        result = infer_market.query(variables=["Market_Uncertainty"], evidence=evidence)
        probs = dict(zip(result.state_names["Market_Uncertainty"], result.values))
        high_prob = probs.get("High", 0) * 100
    except Exception:
        high_prob = 0

    fig = go.Figure(go.Indicator(
        mode="gauge+number",
        value=high_prob,
        title={"text": "시장 불확실성 (High 확률 %)"},
        gauge={
            "axis": {"range": [0, 100]},
            "bar": {"color": "#E74C3C"},
            "steps": [
                {"range": [0, 33], "color": "#2ECC71"},
                {"range": [33, 66], "color": "#F1C40F"},
                {"range": [66, 100], "color": "#E74C3C"}
            ]
        }
    ))
    st.plotly_chart(fig, use_container_width=True)
    st.markdown("---")

    # --- 기존 plus1.py의 기업 분석 메인 로직 ---
    df = load_data()
    if df is None:
        st.error("분석할 종목 데이터(CSV)가 없습니다. 파일 위치와 이름을 확인하세요.")
        return
    company_list = df.index.tolist()

    with st.sidebar:
        st.header("입력 설정")
        st.subheader("1. 재무 분석 성향 (Expert System)")
        invest_type = st.radio("재무 분석에 적용할 투자 성향을 선택하세요:", ['안정형', '공격형'])
        st.subheader("2. 시장 심리 입력 (Fuzzy Logic)")
        fuzzy_style = st.radio("퍼지 분석에 적용할 투자 기간을 선택하세요:", ['단기', '중기', '장기'])
        news_score = st.slider('뉴스 감성 점수 (-100:부정 ~ 100:긍정)', min_value=-100, max_value=100, value=20, step=1)
        investor_score = st.slider('투자 심리도 (0:침체 ~ 100:과열)', min_value=0, max_value=100, value=50, step=1)
        st.info("퍼지 시스템은 선택된 종목과 무관하며, 시장 전체의 심리를 가정합니다.")

    if invest_type == '안정형':
        weights = {k: v[0] for k, v in WEIGHTS.items()}
    else:
        weights = {k: v[1] for k, v in WEIGHTS.items()}

    all_scores = []
    for company_name in company_list:
        selected_data = df.loc[company_name]
        total_score = 0
        for indicator, weight in weights.items():
            value = selected_data.get(indicator, 0)
            criterion = SCORE_CRITERIA.get(indicator)
            points = SCORE_POINTS.get(indicator)
            if criterion and points:
                reverse = indicator in ['PER', 'PBR', '부채비율']
                score = apply_scoring_rules(value, criterion, points, reverse)
                total_score += score * weight
        all_scores.append({'기업명': company_name, '최종 점수': round(total_score, 2)})
    rank_df = pd.DataFrame(all_scores).sort_values(by='최종 점수', ascending=False).reset_index(drop=True)
    rank_df.index = np.arange(1, len(rank_df) + 1)
    rank_df = rank_df.rename_axis('순위')

    if not rank_df.empty:
        best_company_name = rank_df.iloc[0]['기업명']
        best_financial_score = rank_df.iloc[0]['최종 점수']
        best_stock_code = df.loc[best_company_name].get('기업코드', 'Unknown')
        best_company_data = df.loc[best_company_name]
        st.header(f"🥇 '{invest_type}' 성향 기반 **최고 유망 종목** 분석")
        st.markdown(f"**선정 이유:** '{invest_type}' 성향 재무 분석 결과, {len(rank_df)}개 종목 중 **최종 점수 {best_financial_score:.2f}점**으로 1위를 차지했습니다.")
        render_stock_analysis(
            company_name=best_company_name,
            financial_score=best_financial_score,
            stock_code=best_stock_code,
            invest_type=invest_type,
            fuzzy_style=fuzzy_style,
            news_score=news_score,
            investor_score=investor_score,
            company_data=best_company_data,
            weights=weights,
            gemini_client=gemini_client,
            is_best_stock=True
        )
    else:
        st.error("분석할 종목 데이터가 없습니다. CSV 파일과 로딩 설정을 확인해주세요.")

    st.header("📋 개별 종목 상세 분석 (사용자 선택)")
    default_company = rank_df.iloc[0]['기업명'] if not rank_df.empty else company_list[0]
    default_index = company_list.index(default_company)
    company_name_to_inspect = st.selectbox("분석할 회사를 선택하세요:", company_list, index=default_index, key='company_select')
    if company_name_to_inspect:
        selected_financial_score = rank_df[rank_df['기업명'] == company_name_to_inspect]['최종 점수'].iloc[0]
        selected_stock_code = df.loc[company_name_to_inspect].get('기업코드', 'Unknown')
        selected_company_data = df.loc[company_name_to_inspect]
        render_stock_analysis(
            company_name=company_name_to_inspect,
            financial_score=selected_financial_score,
            stock_code=selected_stock_code,
            invest_type=invest_type,
            fuzzy_style=fuzzy_style,
            news_score=news_score,
            investor_score=investor_score,
            company_data=selected_company_data,
            weights=weights,
            gemini_client=gemini_client,
            is_best_stock=False
        )

    st.markdown("---")
    st.header(f"📊 '{invest_type}' 성향 기반 전체 종목 순위 (재무 분석)")
    st.dataframe(rank_df, use_container_width=True)


if __name__ == "__main__":
    main()
