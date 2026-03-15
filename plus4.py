# ------------------------------------------------------------
# ★ 통합 전문가 시스템 (재무+퍼지+기술적) + 시장 불확실성 예측 (베이지안) + Gemini AI 뉴스 분석 (모든 기능 보존 및 그래프 개선)
# ------------------------------------------------------------

import numpy as np
import skfuzzy as fuzz
from skfuzzy import control as ctrl

import streamlit as st
import pandas as pd
import requests
from bs4 import BeautifulSoup
import re
import datetime
import altair as alt

# Gemini 및 GNews 라이브러리 임포트

from gnews import GNews
from google import genai
from typing import List, Dict

import yfinance as yf
from pgmpy.models import DiscreteBayesianNetwork
from pgmpy.estimators import BayesianEstimator
from pgmpy.inference import VariableElimination
import plotly.graph_objects as go


# ===============================================================
# 0. 자동 뉴스 크롤링 + 감성 점수 계산 모듈 (복원/유지)
# ===============================================================

positive_words = [
    # 1. 상승/수익 관련
    "상승", "급등", "폭등", "강세", "호재", "반등", "최고가", "신고가", "우상향",
    "대박", "수익", "이익", "흑자", "성장", "회복", "개선", "증가", "확대",
    
    # 2. 계약/수주/사업
    "계약 체결", "수주", "공급", "제휴", "MOU", "협력", "파트너십",
    "진출", "확장", "선점", "개발 성공", "특허", "승인", "허가", "출시", "런칭",
    "인수", "합병", "M&A", "유치", "확보", "완판",
    
    # 3. 실적/재무
    "어닝 서프라이즈", "사상 최대", "역대급", "최대 실적", "흑자 전환", "매출 증대",
    "영업이익 증가", "순이익 증가", "재무 건전", "배당 확대", "자사주 매입", "소각",
    
    # 4. 시장/투자의견
    "매수", "비중 확대", "목표가 상향", "저평가", "기대감", "주목", "유망",
    "선호", "러브콜", "순매수", "외인 매수", "기관 매수", "골든크로스", "돌파"
]

negative_words = [
    # 1. 하락/손실 관련
    "하락", "급락", "폭락", "약세", "악재", "조정", "최저가", "신저가", "바닥",
    "손실", "적자", "감소", "축소", "둔화", "부진", "침체", "불황", "악화",
    
    # 2. 리스크/불확실성
    "우려", "공포", "불확실", "리스크", "경고", "주의", "의혹", "불투명",
    "긴축", "규제", "제재", "과징금", "벌금", "소송", "피소", "분쟁",
    "수사", "압수수색", "횡령", "배임", "상장폐지", "거래정지", "관리종목",
    
    # 3. 사업/계약 실패
    "해지", "중단", "철수", "포기", "실패", "지연", "보류", "거절", "반려",
    "매각", "부도", "파산", "회생", "워크아웃", "잠식",
    
    # 4. 시장/투자의견
    "매도", "비중 축소", "목표가 하향", "고평가", "거품", "버블", "차익 실현",
    "순매도", "외인 매도", "기관 매도", "데드크로스", "이탈", "공매도", "과열"
]


def fetch_news_titles(query, max_articles=50):
    import urllib.parse
    import time

    encoded_query = urllib.parse.quote(query)
    headers = {
        "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
    }

    titles = []
    page = 1

    # 목표 개수를 채울 때까지 반복
    while len(titles) < max_articles:
        url = f"https://search.daum.net/search?w=news&q={encoded_query}&p={page}"

        try:
            response = requests.get(url, headers=headers, timeout=5)
            soup = BeautifulSoup(response.text, "html.parser")

            found_on_this_page = 0

            links = soup.select('div.item-title a')
            if not links:
                links = soup.select('ul.list_news li a.tit_main')

            # 페이지 내 기사 추출
            for a in links:
                t = a.get_text(strip=True)
                # 중복 제거 후 추가
                if t and t not in titles:
                    titles.append(t)
                    found_on_this_page += 1

                if len(titles) >= max_articles:
                    break

            # 이 페이지에서 뉴스를 하나도 못 찾았다면 더 이상 결과가 없는 것으로 간주하고 종료
            if found_on_this_page == 0:
                break

            page += 1

            if page > 10:
                break

        except Exception as e:
            break

    return titles[:max_articles]


def sentiment_score_korean(text):
    """
    뉴스 제목 기반 감성 점수 계산
    점수 범위: -100 ~ +100
    """
    score = 0

    for w in positive_words:
        if w in text:
            score += 1

    for w in negative_words:
        if w in text:
            score -= 1

    # 1개 단어당 ±20점
    return max(-100, min(100, score * 20))


@st.cache_data
def compute_news_sentiment(query):
    """
    검색 키워드(기업명)로 뉴스 제목을 수집하고 평균 감성 점수 계산
    반환: (평균 점수, 기사 제목 리스트)
    """
    titles = fetch_news_titles(query)
    if not titles:
        return 0, []

    scores = [sentiment_score_korean(t) for t in titles]
    avg_score = int(np.mean(scores))

    return avg_score, titles


# ===============================================================
# I. 퍼지 논리 시스템 (Fuzzy Logic System)
# ===============================================================

news_sentiment = ctrl.Antecedent(np.arange(-100, 101, 1), 'news_sentiment')
investor_sentiment = ctrl.Antecedent(np.arange(0, 101, 1), 'investor_sentiment')
recommendation = ctrl.Consequent(np.arange(-100, 101, 1), 'recommendation')

# 멤버십 함수 정의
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


def get_rules_by_style(style):
    rules = []
    # 공통 규칙
    rule1 = ctrl.Rule(news_sentiment['positive'] & investor_sentiment['high'], recommendation['buy'])
    rule2 = ctrl.Rule(news_sentiment['positive'] & investor_sentiment['medium'], recommendation['strong_buy'])
    rule3 = ctrl.Rule(news_sentiment['positive'] & investor_sentiment['low'], recommendation['strong_buy'])
    rule4 = ctrl.Rule(news_sentiment['negative'], recommendation['sell'])

    rules.extend([rule1, rule2, rule3, rule4])

    if style == '단기':
        rules.append(ctrl.Rule(news_sentiment['negative'] | investor_sentiment['high'], recommendation['strong_sell']))
        rules.append(ctrl.Rule(investor_sentiment['low'], recommendation['hold']))
    elif style == '중기':
        rules.append(ctrl.Rule(news_sentiment['negative'] & investor_sentiment['high'], recommendation['strong_sell']))
        rules.append(ctrl.Rule(investor_sentiment['low'], recommendation['buy']))
    elif style == '장기':
        rules.append(ctrl.Rule(news_sentiment['negative'] & investor_sentiment['high'], recommendation['hold']))
        rules.append(ctrl.Rule(investor_sentiment['low'], recommendation['strong_buy']))

    # 중립 뉴스 규칙
    rules.append(ctrl.Rule(news_sentiment['neutral'], recommendation['hold']))
    return rules


def run_fuzzy_simulation(style, news_score, investor_score):
    rules = get_rules_by_style(style)
    reco_ctrl = ctrl.ControlSystem(rules)
    reco_sim = ctrl.ControlSystemSimulation(reco_ctrl)

    try:
        reco_sim.input['news_sentiment'] = news_score
        reco_sim.input['investor_sentiment'] = investor_score
        reco_sim.compute()
    except Exception:
        return 0, 0, "퍼지 계산 오류"

    final_score = reco_sim.output['recommendation']

    if final_score > 0:
        return round(final_score, 2), 0, None
    else:
        return 0, round(abs(final_score), 2), None
# ===============================================================
# II. 재무 점수 계산용 전문가 시스템 설정
# ===============================================================

WEIGHTS = {
    'PER': (0.03, 0.1), '매출액 증가율': (0.05, 0.15),
    '영업이익 증가율': (0.05, 0.15), '영업이익률': (0.15, 0.1),
    '매출총이익률': (0.1, 0.1), '부채비율': (0.15, 0.05),
    '유동비율': (0.1, 0.05), 'PBR': (0.02, 0.1),
    'ROE': (0.2, 0.15), 'OCF/순이익': (0.15, 0.05)
}

SCORE_CRITERIA = {
    '매출액 증가율': (20, 10, 5, 0),
    '영업이익 증가율': (25, 10, 0, -10),
    '영업이익률': (15, 10, 5, 0),
    '매출총이익률': (40, 30, 20, 10),
    '유동비율': (200, 150, 100, 80),
    'ROE': (20, 15, 10, 5),
    'OCF/순이익': (1.5, 1.2, 0.8, 0.5),
    'PER': (8, 13, 19, 25),
    'PBR': (0.7, 1.1, 1.6, 2.0),
    '부채비율': (50, 100, 150, 200)
}

SCORE_POINTS = {
    '매출액 증가율': (10, 8, 6, 4),
    '영업이익 증가율': (10, 8, 5, 0),
    '영업이익률': (10, 8, 5, 2),
    '매출총이익률': (10, 8, 5, 3),
    '유동비율': (10, 8, 5, 3),
    'ROE': (10, 8, 6, 4),
    'OCF/순이익': (10, 8, 6, 4),
    'PER': (10, 8, 5, 3),
    'PBR': (10, 8, 5, 3),
    '부채비율': (10, 8, 6, 3),
}

def apply_scoring_rules(value, criterion, points, reverse=False):
    if len(criterion) != 4 or len(points) != 4:
        return 0

    c4, c3, c2, c1 = criterion
    p4, p3, p2, p1 = points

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

# ===============================================================
# III. 데이터 로딩 및 스크래핑
# ===============================================================

@st.cache_data
def load_data(file_name="samsung_group_financials_2023_2024.csv"):
    try:
        df = pd.read_csv(file_name, encoding='cp949')
    except:
        try:
            df = pd.read_csv(file_name, encoding='utf-8')
        except Exception as e:
            st.error(f"CSV 로딩 실패: {e}")
            return None

    df['기업코드'] = df['기업명'].str.extract(r'\((.*?)\)').fillna('Unknown')
    df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0])
    df = df.set_index('기업명')
    return df


def get_current_price_naver_by_code(stock_code):
    if stock_code == "Unknown":
        return "코드 없음"

    try:
        url = f"https://finance.naver.com/item/main.naver?code={stock_code}"
        headers = {'User-Agent': 'Mozilla/5.0'}
        r = requests.get(url, headers=headers, timeout=5)
        soup = BeautifulSoup(r.text, 'html.parser')

        elem = soup.select_one('#chart_area > div.rate_info > div > p.no_today > em > span.blind')
        if elem:
            price_text = elem.text.strip().replace(",", "")
            return f"{int(price_text):,}원"

        return "스크래핑 실패"

    except:
        return "네트워크 오류"


@st.cache_data
def get_historical_prices_naver_by_code(stock_code, pages=3):
    if stock_code == "Unknown":
        return pd.DataFrame()

    all_data = []
    headers = {'User-Agent': 'Mozilla/5.0'}

    try:
        for p in range(1, pages + 1):
            url = f"https://finance.naver.com/item/sise_day.naver?code={stock_code}&page={p}"
            r = requests.get(url, headers=headers, timeout=5)
            soup = BeautifulSoup(r.text, 'html.parser')

            rows = soup.select('table.type2 tr')
            for row in rows:
                cols = row.find_all('td')
                if len(cols) == 7:
                    date_text = cols[0].text.strip()
                    price_text = cols[1].text.strip().replace(",", "")

                    if date_text and price_text.isdigit():
                        try:
                            date = datetime.datetime.strptime(date_text, '%Y.%m.%d').date()
                        except:
                            continue

                        all_data.append({'날짜': date, '종가': int(price_text)})

        df = pd.DataFrame(all_data).set_index('날짜')
        df = df[~df.index.duplicated()]
        df = df.sort_index()
        return df.tail(30)
    except:
        return pd.DataFrame()

# ===============================================================
# IV. Gemini를 이용한 실시간 뉴스 분석 함수 (추가 기능)
# ===============================================================

@st.cache_data(ttl=3600)
def get_gemini_analysis(stock_name: str, _client, num_articles: int = 4):
    """
    GNews로 최신 뉴스를 수집하고, Gemini API를 사용하여 투자 상황을 분석합니다.
    """
    client=_client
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

    # 뉴스 데이터 형식화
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

    # Gemini API 프롬프트 작성
    prompt = f"""
    당신은 전문 금융 분석가입니다. 다음은 '{stock_name}' 종목의 최신 뉴스 헤드라인과 요약입니다.
    이 정보를 분석하여 투자자에게 제공할 '현재 상황 설명'을 한국어로 작성해 주세요.
    결과에는 시장 영향 요인, 단기적인 예측을 포함하여 Markdown 형식으로 요약해 주세요.

    **요청 형식:**
    1. **주요 분석 요약 (3줄 이내):** 시장 상황 및 주가에 미치는 가장 중요한 요소를 요약.
    2. **핵심 뉴스 근거 (목록):** 주요 긍정/부정 뉴스를 묶어 목록으로 제시.
    3. **단기적 예측:** 현 뉴스를 기반으로 한 단기적인 주가 방향성 (상승, 하락, 보합)과 이유.

    --- 수집된 뉴스 데이터 ---
    {combined_news_text}
    ---
    """

    # Gemini 모델 호출
    try:
        response = client.models.generate_content(
            model='gemini-2.5-flash',
            contents=prompt
        )
        return response.text, combined_news_text

    except Exception as e:
        return f"Gemini API 호출 중 오류가 발생했습니다: {e}", None


# ===============================================================
# V. 차트 기반 기술적 분석 + 종합 근거 생성
# ===============================================================

def analyze_chart_suitability(history_df, current_price):
    if history_df.empty or current_price == 0:
        return "데이터 부족", "gray", 0, 0, 0

    start_price = history_df['종가'].iloc[0]
    end_price = current_price

    percent_change = ((end_price - start_price) / start_price) * 100
    mean_price = history_df['종가'].mean()
    max_price = history_df['종가'].max()
    min_price = history_df['종가'].min()

    msg = []

    # 추세 분석
    if percent_change > 5:
        trend = "강한 상승 추세"
        msg.append(f"최근 30일간 {percent_change:.2f}% 상승")
    elif percent_change > 0:
        trend = "완만한 상승 추세"
        msg.append(f"최근 30일간 {percent_change:.2f}% 상승 (완만)")
    elif percent_change < -5:
        trend = "강한 하락 추세"
        msg.append(f"최근 30일간 {abs(percent_change):.2f}% 하락")
    else:
        trend = "횡보/중립"
        msg.append("최근 30일 횡보세")

    # 판단
    action = "관망"
    color = "#4682b4"
    action_text = ""

    if current_price > mean_price * 1.05:
        action = "부분 매도/관망"
        color = "#ff6347"
        action_text = "평균 대비 고평가"

    elif current_price < mean_price * 0.95:
        action = "매수 기회"
        color = "#3cb371"
        action_text = "평균 대비 저평가"
    else:
        action_text = "평균치 근접"

    final_text = f"{trend}, {action_text}"
    return final_text, color, max_price, min_price, mean_price


def get_comprehensive_buy_grounds(financial_score, buy_p, sell_p, chart_text):
    grounds = []
    # 1. 재무
    if financial_score >= 8:
        grounds.append(f"재무 펀더멘털 우수 (최종 {financial_score:.2f}점). 장기 투자에 매우 안정적입니다.")
    elif financial_score >= 6:
        grounds.append(f"재무 상태 양호 (최종 {financial_score:.2f}점). 안정적 성장을 기대할 수 있습니다.")
    else:
        grounds.append(f"재무 점수 낮음 (최종 {financial_score:.2f}점). 투자 시 리스크 관리 필요.")

    # 2. 시장 심리 (퍼지)
    fuzzy_diff = buy_p - sell_p
    if fuzzy_diff > 30:
        grounds.append(f"시장 심리 강한 매수 우위 (매수 {buy_p}%). 단기 모멘텀 우수.")
    elif fuzzy_diff >= 10:
        grounds.append(f"시장 심리 매수 우위 (매수 {buy_p}%). 상승 기대감 존재.")
    elif fuzzy_diff < -10:
        grounds.append(f"시장 심리 부정적 (매도 {sell_p}%). 신중한 접근 필요.")
    else:
        grounds.append("시장 심리 중립. 다른 요소(재무/기술적)의 비중이 큽니다.")

    # 3. 기술적 시그널
    if "저평가" in chart_text:
        grounds.append("기술적 분석: 평균 대비 저평가 상태로 매수 기회 가능.")
    elif "고평가" in chart_text:
        grounds.append("기술적 분석: 평균 대비 고평가. 신규 매수는 신중.")
    elif "하락" in chart_text:
        grounds.append("기술적 분석: 하락 추세. 반전 신호 확인 필요.")
    else:
        grounds.append("기술적 분석: 추세 중립. 방향성 확인 필요.")

    # 종합 최종 의견
    if financial_score >= 8 and fuzzy_diff > 10 and "저평가" in chart_text:
        final_opinion = "강력 매수"
    elif financial_score >= 6 and fuzzy_diff > 0:
        final_opinion = "분할 매수 고려"
    elif financial_score < 6 and fuzzy_diff < -10:
        final_opinion = "매도 또는 관망"
    else:
        final_opinion = "관망/중립"

    return grounds, final_opinion


def enhance_final_opinion(opinion):
    """
    최종 투자 의견을 HTML 스타일로 강조
    """
    opinion = opinion.replace("강력 매수", "<b style='color: #d90429;'>강력 매수</b>")
    opinion = opinion.replace("분할 매수 고려", "<b style='color: #2a9d8f;'>분할 매수 고려</b>")
    opinion = opinion.replace("매도 또는 관망", "<b style='color: #f77f00;'>매도 또는 관망</b>")
    opinion = opinion.replace("관망/중립", "<b style='color: #0077b6;'>관망/중립</b>")

    return f"<span style='font-size: 28px;'>🔥 종합 최종 의견: {opinion}</span>"

def calculate_price_targets(current_price, financial_score, fuzzy_score_100):
    financial_weight = financial_score / 10.0
    market_weight = fuzzy_score_100 / 100.0
    composite_upside = financial_weight * 0.7 + market_weight * 0.3

    target_margin = 15 + composite_upside * 10
    target_price = int(current_price * (1 + target_margin / 100))

    sl_margin = 12 - (financial_weight * 5)
    stop_loss = int(current_price * (1 - sl_margin / 100))

    return target_price, stop_loss, target_margin, sl_margin

# ===============================================================
# VI. 종목별 상세 분석 레이아웃 (자동 뉴스 점수 복구됨)
# ===============================================================

def render_stock_analysis(
    company_name,
    financial_score,
    stock_code,
    invest_type,
    fuzzy_style,
    investor_score,
    company_data,
    weights,
    gemini_client, # Gemini Client를 매개변수로 받음
    is_best_stock=False
):
    """
    개별 종목 분석 화면
    """

    # -----------------------------
    # (A) Header
    # -----------------------------
    icon = "🥇" if is_best_stock else "📋"
    st.markdown(
        f"### {icon} **<span style='color:#28a745;'>{company_name}</span>** 통합 분석 상세",
        unsafe_allow_html=True
    )

    # ★★★ 뉴스 감성 분석 자동 실행 (복원된 부분) ★★★
    auto_news_score, news_list = compute_news_sentiment(company_name)

    with st.expander("뉴스 제목/감성 디버그 보기"):
        if not news_list:
            st.write("뉴스 없음 또는 크롤링 실패")
        else:
            for t in news_list:
                st.write(t, "→", sentiment_score_korean(t))


    st.markdown(
        f"**자동 뉴스 감성 점수:** <span style='color:#ff8800;'>{auto_news_score}</span>",
        unsafe_allow_html=True
    )
    # ★★★ 복원된 부분 끝 ★★★

    current_price_str = get_current_price_naver_by_code(stock_code)
    try:
        current_price_num = int(current_price_str.replace("원", "").replace(",", ""))
    except:
        current_price_num = 0
        
    st.markdown(
        f"**재무 점수:** {financial_score:.2f}점 | **현재 주가:** <span style='color:#1e90ff;'>{current_price_str}</span>",
        unsafe_allow_html=True
    )

    st.markdown("---")
    
    # -----------------------------------------------------------------------
    # (B) Gemini AI 기반 실시간 뉴스 요약 및 시장 영향 분석 (추가된 섹션)
    # -----------------------------------------------------------------------
    st.markdown("##### 📰 **Gemini AI 기반 실시간 뉴스 요약 및 시장 영향 분석**")

    gemini_analysis, collected_news_text = get_gemini_analysis(company_name, gemini_client)

    if gemini_analysis.startswith("Gemini API 클라이언트가"):
        st.error(gemini_analysis)
    elif gemini_analysis.startswith("뉴스 수집 오류") or gemini_analysis.startswith("Gemini API 호출 중 오류"):
        st.error(gemini_analysis)
    else:
        st.markdown(gemini_analysis) # Gemini 분석 결과를 Markdown으로 출력
        with st.expander("수집된 뉴스 헤드라인 보기"):
            st.code(collected_news_text, language='text')

    st.markdown("---")
    
    # -----------------------------
    # (C) 퍼지 계산
    # -----------------------------
    # 주가 데이터 가져오기 및 기술적 분석 (max_price, min_price를 여기서 계산)
    history_df = get_historical_prices_naver_by_code(stock_code)
    chart_text, color, max_price, min_price, mean_price = analyze_chart_suitability(history_df, current_price_num)

    buy_p, sell_p, error = run_fuzzy_simulation(
        fuzzy_style,
        auto_news_score,   # ★★★ 복원된 자동 점수 사용 ★★★
        investor_score
    )
    fuzzy_score_100 = buy_p - sell_p if not error else 0

    # -----------------------------
    # (D) 목표가 계산
    # -----------------------------
    
    has_price = False
    if current_price_num > 0:
        try:
            target_price, stop_loss_price, target_margin, sl_margin = calculate_price_targets(
                current_price_num,
                financial_score,
                fuzzy_score_100
            )
            has_price = True
        except:
            pass

    # -----------------------------
    # (E) 3-column metrics
    # -----------------------------
    col1, col2, col3 = st.columns(3)

    with col1:
        if error:
            st.error("퍼지 분석 실패")
        else:
            if buy_p > 0:
                st.metric("시장 심리 추천", f"매수 {buy_p}%")
            elif sell_p > 0:
                st.metric("시장 심리 추천", f"매도 {sell_p}%")
            else:
                st.metric("시장 심리 추천", "중립")

    with col2:
        if has_price:
            st.metric("🎯 목표가", f"{target_price:,}원", f"+{target_margin:.1f}%")
        else:
            st.warning("목표가 계산 불가")

    with col3:
        if has_price:
            st.metric("🛑 손절가", f"{stop_loss_price:,}원", f"-{sl_margin:.1f}%", delta_color="inverse")
        else:
            st.warning("손절가 계산 불가")

    st.markdown("---")

    # -----------------------------
    # (F) 10개 재무 지표 테이블
    # -----------------------------
    st.markdown("#### 🔍 10개 재무 지표 및 성향별 점수")

    detail_list = []
    for indicator, weight in weights.items():
        value = company_data.get(indicator, "N/A")
        is_reverse = indicator in ['PER', 'PBR', '부채비율']

        if isinstance(value, (int, float)):
            score = apply_scoring_rules(
                value,
                SCORE_CRITERIA[indicator],
                SCORE_POINTS[indicator],
                is_reverse
            )
            score_txt = f"{score:.1f}점"
            val_txt = f"{value:,}"
        else:
            score_txt = "N/A"
            val_txt = value

        detail_list.append({
            "지표": indicator,
            "값": val_txt,
            "점수": score_txt,
            "가중치": f"{weight * 100:.0f}%"
        })

    st.dataframe(pd.DataFrame(detail_list), hide_index=True, use_container_width=True)

    st.markdown("---")

    # -----------------------------
    # (G) 주가 기술적 분석
    # -----------------------------

    grounds_list, final_opinion = get_comprehensive_buy_grounds(
        financial_score, buy_p, sell_p, chart_text
    )

    st.markdown(
        f"<div style='padding:20px;border-radius:10px;background:#f0f2f6;border:3px solid {color};'>",
        unsafe_allow_html=True
    )
    st.markdown(enhance_final_opinion(final_opinion), unsafe_allow_html=True)
    st.markdown("</div>", unsafe_allow_html=True)

    st.markdown("#### 📌 세부 근거")
    for g in grounds_list:
        st.markdown(f"- {g}")

    st.markdown("---")

    # -----------------------------
    # (H) 최근 30일 주가 차트 (최고가/최저가 표시 기능 추가)
    # -----------------------------
    st.markdown("#### 📈 최근 30 거래일 주가")

    if not history_df.empty:
        df_plot = history_df.reset_index()

        start = df_plot['종가'].iloc[0]
        end = df_plot['종가'].iloc[-1]
        diff = end - start
        pct = diff / start * 100

        st.metric("최근 변동률", f"{end:,}원", f"{pct:+.2f}% ({diff:+,}원)")

        # --- 차트 생성 시작 ---
        base = alt.Chart(df_plot).encode(
            x=alt.X('날짜:T', axis=alt.Axis(format='%Y.%m.%d')),
            y=alt.Y('종가:Q', title='종가 (원)')
        )

        # 1. Price Line
        price_line = base.mark_line(color='#106c59', strokeWidth=3).encode(
            tooltip=['날짜:T', alt.Tooltip('종가:Q', format=',.0f', title='종가')]
        )

        # 2. Max Price Rule (Horizontal Line)
        max_rule = alt.Chart(pd.DataFrame({'y_max': [max_price]})).mark_rule(color='red', strokeDash=[3, 3]).encode(
            y=alt.Y('y_max:Q', title='종가'),
            tooltip=[alt.Tooltip('y_max', title='최고가', format=',.0f')]
        )
        
        # Max Price Text Label (Placed on the right edge)
        max_text = alt.Chart(pd.DataFrame({'y_max': [max_price], 'label': [f'최고가: {int(max_price):,}원']})).mark_text(
            align='right',
            baseline='bottom',
            dx=-5,
            dy=-5,
            color='red',
            fontSize=11
        ).encode(
            y=alt.Y('y_max:Q', title='종가'),
            text='label'
        )

        # 3. Min Price Rule (Horizontal Line)
        min_rule = alt.Chart(pd.DataFrame({'y_min': [min_price]})).mark_rule(color='blue', strokeDash=[3, 3]).encode(
            y=alt.Y('y_min:Q', title='종가'),
            tooltip=[alt.Tooltip('y_min', title='최저가', format=',.0f')]
        )

        # Min Price Text Label (Placed on the right edge)
        min_text = alt.Chart(pd.DataFrame({'y_min': [min_price], 'label': [f'최저가: {int(min_price):,}원']})).mark_text(
            align='right',
            baseline='top',
            dx=-5,
            dy=5,
            color='blue',
            fontSize=11
        ).encode(
            y=alt.Y('y_min:Q', title='종가'),
            text='label'
        )
        
        # 4. Layering and Display
        chart = alt.layer(
            price_line,
            max_rule,
            max_text,
            min_rule,
            min_text
        ).interactive() # 줌/패닝 기능 활성화

        st.altair_chart(chart, use_container_width=True)
        # --- 차트 생성 끝 ---

    else:
        st.warning("주가 데이터 없음")

    # -----------------------------
    # (I) 네이버 금융 링크
    # -----------------------------
    if stock_code != "Unknown":
        url = f"https://finance.naver.com/item/main.naver?code={stock_code}"
        st.markdown(f"[네이버 금융 바로가기]({url})")

    st.markdown("---")

# ===============================================================
# VII. 시장 불확실성 예측 시스템 클래스 (UnhashableParamError 수정됨)
# ===============================================================

class MarketUncertaintyPredictor:
    @st.cache_data(ttl=3600)
    def _get_market_data(_self):
        data = {}
        # yfinance를 사용하여 실시간 데이터 가져오기 (실패 시 기본값)
        try:
            fx = yf.Ticker("USDKRW=X").history(period="1d")
            data["USD_KRW"] = round(fx["Close"].iloc[-1], 2)
        except:
            data["USD_KRW"] = 1300

        try:
            dxy = yf.Ticker("DX-Y.NYB").history(period="1d")
            data["DXY"] = round(dxy["Close"].iloc[-1], 2)
        except:
            data["DXY"] = 102

        try:
            vix = yf.Ticker("^VIX").history(period="1d")
            data["VIX"] = round(vix["Close"].iloc[-1], 2)
        except:
            data["VIX"] = 20

        try:
            rate = yf.Ticker("^TNX").history(period="1d")
            data["Interest_Rate"] = round(rate["Close"].iloc[-1] / 10, 2)
        except:
            data["Interest_Rate"] = 3

        data["GDP_Growth"] = 2.1  # 예시 고정값
        return data

    def __init__(self):
        self.market_data = self._get_market_data()
        self.model = self._build_and_fit_model()
        self.infer = VariableElimination(self.model)

    def _categorize(self, value, thresholds):
        if value < thresholds[0]:
            return "Low"
        elif value < thresholds[1]:
            return "Medium"
        else:
            return "High"

    def _build_model(self):
        model = DiscreteBayesianNetwork([
            ("Interest_Rate", "Market_Uncertainty"),
            ("USD_KRW", "Market_Uncertainty"),
            ("DXY", "Market_Uncertainty"),
            ("VIX", "Market_Uncertainty"),
            ("GDP_Growth", "Market_Uncertainty")
        ])
        return model

    def _generate_sample_data(self, n=2000):
        np.random.seed(0)
        data = pd.DataFrame({
            "Interest_Rate": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
            "USD_KRW": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
            "DXY": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
            "VIX": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
            "GDP_Growth": np.random.choice(["Low", "Medium", "High"], n, p=[0.30, 0.40, 0.30])
        })

        def uncertainty(row):
            score = 0
            score += {"Low": 1, "Medium": 2, "High": 3}[row["Interest_Rate"]]
            score += {"Low": 1, "Medium": 2, "High": 3}[row["USD_KRW"]]
            score += {"Low": 1, "Medium": 2, "High": 3}[row["DXY"]]
            score += {"Low": 1, "Medium": 2, "High": 3}[row["VIX"]]
            score -= {"Low": 1, "Medium": 0, "High": 0}[row["GDP_Growth"]]

            if score >= 9:
                return "High"
            elif score >= 6:
                return "Medium"
            else:
                return "Low"

        data["Market_Uncertainty"] = data.apply(uncertainty, axis=1)
        return data

    def _build_and_fit_model(self):
        model = self._build_model()
        data = self._generate_sample_data()

        model.fit(data, estimator=BayesianEstimator, prior_type='dirichlet', pseudo_counts=1)
        return model

    def predict_uncertainty(self):
        evidence = {
            "Interest_Rate": self._categorize(self.market_data["Interest_Rate"], [3, 5]),
            "USD_KRW": self._categorize(self.market_data["USD_KRW"], [1250, 1350]),
            "DXY": self._categorize(self.market_data["DXY"], [100, 106]),
            "VIX": self._categorize(self.market_data["VIX"], [15, 25]),
            "GDP_Growth": self._categorize(self.market_data["GDP_Growth"], [1.5, 3])
        }

        try:
            result = self.infer.query(variables=["Market_Uncertainty"], evidence=evidence)
            probs = dict(zip(result.state_names["Market_Uncertainty"], result.values))

            return probs, evidence
        except Exception as e:
            return None, evidence

    def render_analysis(self, probs, evidence):
        st.subheader("📊 베이지안 네트워크 기반 시장 불확실성 예측")

        if not probs:
            st.error("시장 예측 모델 분석에 실패했습니다.")
            return

        high_prob = probs.get("High", 0) * 100

        # 1. 시장 지표 요약
        col1, col2, col3, col4, col5 = st.columns(5)
        col1.metric("💵 USD/KRW", f"{self.market_data['USD_KRW']}", help=f"범주: {evidence['USD_KRW']}")
        col2.metric("💰 금리 (10Y)", f"{self.market_data['Interest_Rate']}%", help=f"범주: {evidence['Interest_Rate']}")
        col3.metric("💹 달러 인덱스 (DXY)", f"{self.market_data['DXY']}", help=f"범주: {evidence['DXY']}")
        col4.metric("📉 공포지수 (VIX)", f"{self.market_data['VIX']}", help=f"범주: {evidence['VIX']}")
        col5.metric("🌏 GDP 성장률", f"{self.market_data['GDP_Growth']}%", help=f"범주: {evidence['GDP_Growth']}")

        st.markdown("---")

        # 2. 불확실성 게이지 차트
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

        # 3. 상세 예측 확률
        st.markdown("#### 🔬 상세 확률 분포")
        prob_df = pd.DataFrame({
            "확률": [probs.get("Low", 0), probs.get("Medium", 0), probs.get("High", 0)]
        }, index=["Low", "Medium", "High"])
        st.dataframe(prob_df.style.format({'확률': '{:.2%}'}), use_container_width=True)

        st.caption("💡 모델은 확률적 판단을 기반으로 하며, 실제 시장 변동성과 차이가 있을 수 있습니다. (Low=안정, High=불확실성 증가)")

        st.markdown("---")


# ===============================================================
# VIII. Streamlit 메인 앱 (main 함수에 기능 통합)
# ===============================================================

def main():
    st.set_page_config(layout="wide")
    st.title("📈 통합 전문가 시스템 기반 기업 및 시장 분석 ")
    st.markdown("재무 + 시장 심리(자동 뉴스 감성 + 퍼지) + 기술적 분석을 종합한 **기업 분석**과 **시장 불확실성** 예측 시스템입니다.")
    st.markdown("---")

    # [신규 추가] Gemini Client 초기화
    gemini_client = None
    try:
        # 환경 변수 GEMINI_API_KEY를 자동으로 찾습니다.
        gemini_client = genai.Client()
    except Exception:
        # API 키를 찾지 못할 경우 클라이언트를 None으로 설정합니다.
        st.sidebar.warning("❌ Gemini API 키를 찾을 수 없습니다. 실시간 뉴스 분석 기능이 비활성화됩니다. 환경 변수(GEMINI_API_KEY)를 확인하세요.")


    # ----------------------------------------------------------
    # 1. 시장 불확실성 예측 시스템 실행
    # ----------------------------------------------------------
    st.header("🌐 전체 시장 분석: 불확실성 예측")
    predictor = MarketUncertaintyPredictor()

    probs, evidence = predictor.predict_uncertainty()
    predictor.render_analysis(probs, evidence)


    # ----------------------------------------------------------
    # 2. CSV 데이터 로딩
    # ----------------------------------------------------------
    df = load_data()
    if df is None:
        st.stop()

    company_list = df.index.tolist()
    st.header("🏢 기업 투자 분석")
    st.markdown("---")

    # ----------------------------------------------------------
    # 3. Sidebar 설정 (퍼지 시스템 입력값)
    # ----------------------------------------------------------
    with st.sidebar:
        st.header("기업 분석 설정")

        # 투자 성향 (재무 가중치)
        st.subheader("1. 재무 분석 성향")
        invest_type = st.radio(
            "재무 분석 투자 성향:",
            ['안정형', '공격형']
        )

        st.subheader("2. 시장 심리 입력 (Fuzzy)")
        # 퍼지 시스템 투자 기간
        fuzzy_style = st.radio(
            "시장 심리 분석 기준(투자 기간):",
            ['단기', '중기', '장기']
        )

        # 투자 심리(군중 심리)
        investor_score = st.slider(
            "투자자 심리도 (0 = 냉각, 100 = 과열)",
            0, 100, 50
        )
        st.info("💡 퍼지 시스템의 '뉴스 감성 점수'는 자동으로 계산됩니다.")

    # ----------------------------------------------------------
    # 4. 재무 점수 계산 (모든 종목)
    # ----------------------------------------------------------
    if invest_type == '안정형':
        weights = {k: v[0] for k, v in WEIGHTS.items()}
    else:
        weights = {k: v[1] for k, v in WEIGHTS.items()}

    all_scores = []
    for company_name in company_list:
        company_data = df.loc[company_name]
        total_score = 0

        for indicator, weight in weights.items():
            value = company_data.get(indicator, 0)
            criterion = SCORE_CRITERIA.get(indicator)
            points = SCORE_POINTS.get(indicator)
            reverse = indicator in ['PER', 'PBR', '부채비율']

            score = apply_scoring_rules(value, criterion, points, reverse)
            total_score += score * weight

        all_scores.append({"기업명": company_name, "최종 점수": round(total_score, 2)})

    rank_df = pd.DataFrame(all_scores).sort_values(by="최종 점수", ascending=False)
    rank_df = rank_df.reset_index(drop=True)
    rank_df.index += 1

    # ----------------------------------------------------------
    # 5. 최고 유망 종목(1위 종목) 자동 분석
    # ----------------------------------------------------------
    best_company_name = rank_df.iloc[0]["기업명"]
    best_financial_score = rank_df.iloc[0]["최종 점수"]
    best_stock_code = df.loc[best_company_name].get("기업코드", "Unknown")
    best_company_data = df.loc[best_company_name]

    st.header(f"🥇 '{invest_type}' 성향 기반 최고 유망 종목")
    st.markdown(
        f"**{len(rank_df)}개 종목 중 1위: <span style='color:#28a745; font-size:24px;'>{best_company_name}</span>** "
        f"(재무 점수 {best_financial_score:.2f}점)",
        unsafe_allow_html=True
    )

    render_stock_analysis(
        company_name=best_company_name,
        financial_score=best_financial_score,
        stock_code=best_stock_code,
        invest_type=invest_type,
        fuzzy_style=fuzzy_style,
        investor_score=investor_score,
        company_data=best_company_data,
        weights=weights,
        gemini_client=gemini_client,
        is_best_stock=True
    )

    # ----------------------------------------------------------
    # 6. 사용자 선택 종목 분석
    # ----------------------------------------------------------
    st.header("📋 개별 종목 상세 분석")

    default_index = company_list.index(best_company_name)
    company_name_to_inspect = st.selectbox(
        "분석할 회사를 선택하세요:",
        company_list,
        index=default_index
    )

    selected_fin_score = rank_df[rank_df["기업명"] == company_name_to_inspect]["최종 점수"].iloc[0]
    selected_company_data = df.loc[company_name_to_inspect]
    selected_stock_code = df.loc[company_name_to_inspect].get("기업코드", "Unknown")

    render_stock_analysis(
        company_name=company_name_to_inspect,
        financial_score=selected_fin_score,
        stock_code=selected_stock_code,
        invest_type=invest_type,
        fuzzy_style=fuzzy_style,
        investor_score=investor_score,
        company_data=selected_company_data,
        weights=weights,
        gemini_client=gemini_client,
        is_best_stock=False
    )

    # ----------------------------------------------------------
    # 7. 전체 종목 순위
    # ----------------------------------------------------------
    st.header(f"📊 '{invest_type}' 성향 전체 재무 순위")
    st.dataframe(rank_df, use_container_width=True)


# ===============================================================
# 앱 실행
# ===============================================================
if __name__ == "__main__":
    main()