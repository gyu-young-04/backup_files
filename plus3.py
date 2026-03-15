# 필요한 라이브러리 전체 임포트
import numpy as np
import skfuzzy as fuzz
from skfuzzy import control as ctrl

import streamlit as st # 웹 앱 개발에 이용하는 라이브러리
import pandas as pd # 데이터처리
import requests # 웹 요청
from bs4 import BeautifulSoup # 웹 스크래핑
import re # 정규 표현식 (현재 사용되지 않지만 기존 코드에 있었으므로 유지)
import datetime # 날짜 처리를 위한 라이브러리
import altair as alt # 차트 시각화 제어를 위해 추가

# Gemini 및 GNews 라이브러리 임포트
from gnews import GNews
from google import genai
from typing import List, Dict

import yfinance as yf
from pgmpy.models import DiscreteBayesianNetwork
from pgmpy.estimators import BayesianEstimator  # 변경: BayesianEstimator 사용
from pgmpy.inference import VariableElimination
import plotly.graph_objects as go

# --- I. 퍼지 논리 시스템 (Fuzzy Logic System) 정의 ---

# 1. 입력 변수 및 출력 변수 정의
news_sentiment = ctrl.Antecedent(np.arange(-100, 101, 1), 'news_sentiment')
investor_sentiment = ctrl.Antecedent(np.arange(0, 101, 1), 'investor_sentiment')
recommendation = ctrl.Consequent(np.arange(-100, 101, 1), 'recommendation')

# 2. 멤버십 함수 정의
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

# 3. 투자 성향별 퍼지 규칙(Rule) 정의
def get_rules_by_style(style):
    rules = []
    # (공통 규칙)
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
    elif style == '장기':
        rule5 = ctrl.Rule(news_sentiment['negative'] & investor_sentiment['high'], recommendation['hold'])
        rule6 = ctrl.Rule(investor_sentiment['low'], recommendation['strong_buy'])
        rules.extend([rule1, rule2, rule3, rule4, rule5, rule6])

    # 중립 뉴스에 대한 추가 규칙 (보류)
    rule_neutral_hold = ctrl.Rule(news_sentiment['neutral'], recommendation['hold'])
    rules.append(rule_neutral_hold)
    return rules


# 4. 시뮬레이션 실행 함수
def run_fuzzy_simulation(style, news_score, investor_score):
    """퍼지 시스템을 실행하고 결과를 반환합니다."""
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
    except ValueError as e:
        return 0, 0, f"계산 오류: {e} (입력값이 멤버십 함수 범위 내에 있는지 확인하세요.)"
    
    final_score = reco_simulation.output['recommendation']
    
    if final_score > 0:
        buy_percentage = round(final_score, 2)
        sell_percentage = 0
    else:
        buy_percentage = 0
        sell_percentage = round(abs(final_score), 2)
        
    return buy_percentage, sell_percentage, None # 에러가 없을 경우 None 반환


# 5. 목표가 및 손절가 계산 함수
def calculate_price_targets(current_price, financial_score, fuzzy_score_100):
    """
    현재 가격을 기준으로 재무 점수와 퍼지 점수(매수-매도 강도)를 반영하여 목표가 및 손절가를 계산합니다.
    """
    financial_weight = financial_score / 10.0 # 0.0 ~ 1.0
    market_weight = fuzzy_score_100 / 100.0   # -1.0 ~ 1.0
    composite_upside_factor = (financial_weight * 0.7) + (market_weight * 0.3)
    base_target_margin = 15.0 
    target_adjustment = 10.0 
    final_target_margin = base_target_margin + (composite_upside_factor * target_adjustment)
    target_price = current_price * (1 + final_target_margin / 100)
    target_price_rounded = int(round(target_price))
    base_sl_margin = 12.0
    sl_adjustment = 5.0
    final_sl_margin = base_sl_margin - (financial_weight * sl_adjustment)
    stop_loss_price = current_price * (1 - final_sl_margin / 100)
    stop_loss_price_rounded = int(round(stop_loss_price))
    
    return target_price_rounded, stop_loss_price_rounded, final_target_margin, final_sl_margin


# --- II. 전문가 시스템 (Expert System) 지식 베이스 및 추론 엔진 ---

# 1. 지식베이스 - (1) 투자 성향별 가중치 설정
WEIGHTS = {
    'PER': (0.03, 0.1), '매출액 증가율': (0.05, 0.15),
    '영업이익 증가율': (0.05, 0.15), '영업이익률': (0.15, 0.1),
    '매출총이익률': (0.1, 0.1), '부채비율': (0.15, 0.05),      
    '유동비율': (0.1, 0.05), 'PBR': (0.02, 0.1),
    'ROE': (0.2, 0.15), 'OCF/순이익': (0.15, 0.05)
}

# 2. 지식베이스 - (2) 지표별 점수 부여 기준
SCORE_CRITERIA = {
    '매출액 증가율': (20, 10, 5, 0), '영업이익 증가율': (25, 10, 0, -10),
    '영업이익률': (15, 10, 5, 0), '매출총이익률': (40, 30, 20, 10),      
    '유동비율': (200, 150, 100, 80), 'ROE': (20, 15, 10, 5),      
    'OCF/순이익': (1.5, 1.2, 0.8, 0.5), 'PER': (8, 13, 19, 25),      
    'PBR': (0.7, 1.1, 1.6, 2.0), '부채비율': (50, 100, 150, 200)
}

# 3. 지식베이스 - (3) 지표 단계별 부여 점수
SCORE_POINTS = {
    '매출액 증가율': (10, 8, 6, 4), '영업이익 증가율': (10, 8, 5, 0),
    '영업이익률': (10, 8, 5, 2), '매출총이익률': (10, 8, 5, 3),
    '유동비율': (10, 8, 5, 3), 'ROE': (10, 8, 6, 4),
    'OCF/순이익': (10, 8, 6, 4), 'PER': (10, 8, 5, 3),
    'PBR': (10, 8, 5, 3), '부채비율': (10, 8, 6, 3),
}

# 4. 전문가 시스템- 추론 엔진 (Inference Engine) 함수
def apply_scoring_rules(value, criterion, points, reverse=False):
    # Series면 단일 값으로 변환
    if isinstance(value, pd.Series):
        value = value.iloc[-1]

    # points가 4개 이하이면 자동 보정 (뒤에 0을 붙여 5개로 맞춤)
    if len(points) < 5:
        points = list(points) + [0] * (5 - len(points))

    c1, c2, c3, c4 = criterion
    p1, p2, p3, p4, p5 = points

    if reverse:
        if value >= c1: return p1
        if value >= c2: return p2
        if value >= c3: return p3
        if value >= c4: return p4
        return p5
    else:
        if value <= c4: return p4
        if value <= c3: return p3
        if value <= c2: return p2
        if value <= c1: return p1
        return p5      


# --- III. 데이터 로딩 및 웹 스크래핑 함수 ---

# CSV 파일 로딩 함수
@st.cache_data
def load_data(file_name="samsung_group_financials_2023_2024.csv"):
    """CSV 파일을 읽어와 데이터프레임으로 반환합니다."""
    try:
        df = pd.read_csv(file_name, encoding='cp949')      
    except Exception:
        try:
            df = pd.read_csv(file_name, encoding='utf-8')
        except Exception as e_final:       
            st.error(f"데이터 로딩 중 오류 발생: 파일을 cp949와 utf-8로 읽을 수 없습니다. ({e_final})")
            st.error(f"CSV 파일 '{file_name}'이 스크립트와 같은 경로에 있는지 확인하고, 파일 이름을 확인해주세요.")
            return None
        
    df['기업코드'] = df['기업명'].str.extract(r'\((.*?)\)').fillna('Unknown')      
    df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0])
    df = df.set_index('기업명')      
    return df

# 현재 주가 웹 스크래핑 함수
def get_current_price_naver_by_code(stock_code):
    """네이버 증권 종목 페이지에서 현재 주가를 웹 스크래핑하여 반환합니다."""
    if stock_code == 'Unknown':
        return "코드 없음"
        
    try:
        url = f"https://finance.naver.com/item/main.naver?code={stock_code}"
        headers = {
            'User-Agent': 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36'
        }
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

# 과거 주가 웹 스크래핑 함수
@st.cache_data
def get_historical_prices_naver_by_code(stock_code, pages=3): # 3페이지 (약 30거래일) 스크래핑 시도
    """네이버 증권 시세 페이지에서 최근 30거래일 가량의 실제 주가 데이터를 스크래핑합니다."""
    if stock_code == 'Unknown':
        return pd.DataFrame()
        
    all_data = []
    headers = {
        'User-Agent': 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36'
    }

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
                            date = datetime.date.today()  # 에러 처리
                            
                        price = int(price_text)
                        all_data.append({'날짜': date, '종가': price})

        if not all_data:
            return pd.DataFrame()

        df_history = pd.DataFrame(all_data).set_index('날짜')
        df_history = df_history[~df_history.index.duplicated(keep='first')]
        df_history = df_history.sort_index(ascending=True)
        return df_history.tail(30)  # 최근 30개 데이터만 반환

    except requests.exceptions.RequestException:
        return pd.DataFrame()
    except Exception as e:
        return pd.DataFrame()

# ----------------------------------------------------------------------------------
# V. Gemini를 이용한 실시간 뉴스 분석 함수
# ----------------------------------------------------------------------------------
# Streamlit의 cache를 이용하여 불필요한 API 호출을 막습니다.

@st.cache_data(ttl=3600) # 1시간 캐시 (뉴스 빈도 고려)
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
        # Gemini 분석 결과와 수집된 뉴스 요약을 튜플로 반환
        return response.text, combined_news_text

    except Exception as e:
        return f"Gemini API 호출 중 오류가 발생했습니다: {e}", None


# --- VI. 기존 분석 함수 (IV. 신규 추가된 분석 함수) ---

def analyze_chart_suitability(history_df, current_price):
    """
    주가 데이터를 기반으로 현재 시점의 매수 적절성을 분석하고 텍스트 및 색상을 반환합니다.
    """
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
    
    # A. 추세 분석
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
        
    # B. 매수/매도 적절성 판단
    action = "관망/보류"
    action_color = "#4682b4" # SteelBlue (기본)

    if current_price > mean_price * 1.05 and trend in ["강한 상승 추세", "완만한 상승 추세"]:
        action = "부분 매도 또는 관망"
        action_color = "#ff6347" # Tomato Red
        analysis_text.append(f"현재 가격({current_price:,}원)은 30일 평균({mean_price:,.0f}원) 대비 **높은 수준**입니다. 단기 과열에 대한 관망이 필요합니다.")
        
    elif current_price < mean_price * 0.95 and trend in ["강한 상승 추세", "완만한 상승 추세"]:
        action = "적극 매수 고려"
        action_color = "#3cb371" # MediumSeaGreen
        analysis_text.append(f"현재 가격({current_price:,}원)이 30일 평균({mean_price:,.0f}원) 대비 **저평가 국면**입니다. 상승 추세 내 눌림목으로 판단됩니다.")
        
    elif trend == "강한 하락 추세":
        action = "추세 반전 관망"
        action_color = "#ffb84d" # Orange
        analysis_text.append("하락 추세가 강합니다. 확실한 **추세 반전 시그널**을 확인한 후 매수를 고려하는 것이 안전합니다.")

    elif trend == "횡보/중립 추세":
        if current_price < min_price * 1.01:
            action = "매수 고려 (저점 매수)"
            action_color = "#ffb84d" # Orange (Bottom fishing/High Risk)
            analysis_text.append(f"주가가 **30일 최저점({min_price:,}원) 근처**에 있으나, 추세의 힘이 약하므로 분할 매수를 추천합니다.")
        else:
            action = "관망/보류"
            action_color = "#4682b4" # SteelBlue
            analysis_text.append("현재 **뚜렷한 매수 시그널이 약하며**, 확실한 추세 형성까지 관망하는 것이 좋습니다.")

    else:
        action = "분할 매수 고려"
        action_color = "#1e90ff" # DodgerBlue
        analysis_text.append("주가가 평균치에 근접해 있으며, 재무 펀더멘털이 강하므로 **분할 매수를 고려**해볼 수 있습니다.")
        
    final_text = f"**최종 매수 의견: {action}**\n\n- 추세 분석: {analysis_text[0]}\n- 현재 가격 위치: {analysis_text[1]}"
    
    return final_text, action_color, max_price, min_price, mean_price


def get_comprehensive_buy_grounds(financial_score, buy_p, sell_p, chart_analysis_text):
    """재무, 시장 심리, 기술적 분석 결과를 종합하여 매수/매도 근거를 생성합니다."""
    grounds = []
    
    # 1. 펀더멘털 (재무 안정성) 근거
    if financial_score >= 8:
        grounds.append(f"**펀더멘털 (재무 안정성):** 최종 재무 점수가 **{financial_score:.2f}점**으로 탁월합니다. 장기 투자 관점에서 **강력한 안전 마진**을 제공합니다.")
    elif financial_score >= 6:
        grounds.append(f"**펀더멘털 (재무 건전성):** 재무 점수가 **{financial_score:.2f}점**으로 양호합니다. 투자 성향에 적합한 **안정적인 성장 기반**을 갖추고 있습니다.")
    else:
        grounds.append(f"**펀더멘털 (재무 주의):** 재무 점수가 **{financial_score:.2f}점**으로 보통 이하입니다. **재무적 리스크 관리**가 필수적입니다.")

    # 2. 시장 심리 (퍼지 논리) 근거
    fuzzy_diff = buy_p - sell_p
    if fuzzy_diff > 30: 
        grounds.append(f"**시장 심리 (단기 모멘텀):** 퍼지 추천 강도가 **매수 {buy_p}%**로 매우 높습니다. **긍정적인 모멘텀**을 형성하고 있음을 시사합니다.")
    elif fuzzy_diff >= 10: 
        grounds.append(f"**시장 심리 (모멘텀):** 퍼지 추천 강도가 **매수 {buy_p}%**로 양호합니다. 시장 심리가 **매수 우위**를 점하고 있습니다.")
    elif fuzzy_diff < -10: 
        grounds.append(f"**시장 심리 (리스크):** 퍼지 추천 강도가 **매도 {sell_p}%**로 부정적입니다. 시장 심리가 **경계 국면**이므로 신중해야 합니다.")
    else: 
        grounds.append(f"**시장 심리 (중립):** 퍼지 추천 강도가 중립에 가깝습니다. **뚜렷한 시장 심리 영향은 없으며**, 재무 및 기술적 분석에 의존해야 합니다.")

    # 3. 기술적 타이밍 (차트 분석) 근거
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

    # 4. 종합 최종 의견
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
    """최종 의견 문자열을 HTML로 변환하여 크기를 키우고 중요 단어를 강조합니다."""
    
    # 1. 강조 키워드 정의 및 치환 (굵은 글씨 및 색상 추가)
    opinion = opinion.replace("강력 매수", "<b style='color: #d90429;'>강력 매수</b>")
    opinion = opinion.replace("분할 매수 고려", "<b style='color: #2a9d8f;'>분할 매수 고려</b>")
    opinion = opinion.replace("매도 또는 전량 관망", "<b style='color: #f77f00;'>매도 또는 전량 관망</b>")
    opinion = opinion.replace("관망/보류", "<b style='color: #0077b6;'>관망/보류</b>")
    
    # 2. 전체 크기 증가 (font-size: 28px 사용)
    return f"<span style='font-size: 28px;'>🔥 종합 최종 의견: {opinion}</span>"


# ----------------------------------------------------------------------------------
# VII. 분석 결과를 출력하는 통합 함수 (Gemini 결과 표시 기능 추가)
# ----------------------------------------------------------------------------------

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
    gemini_client, # Gemini Client를 매개변수로 받음
    is_best_stock=False
):
    """
    개별 종목의 상세 분석 결과를 출력하고 Gemini 분석 결과를 포함하여 표시합니다.
    """
    
    # --- 1. 헤더 및 기본 정보 ---
    icon = '🥇' if is_best_stock else '📋'
    header_markdown = f"### {icon} **<span style='color:#28a745;'>{company_name}</span>** 통합 분석 상세"
    st.markdown(header_markdown, unsafe_allow_html=True)
    
    current_price_str = get_current_price_naver_by_code(stock_code)
    st.markdown(f"**재무 점수:** {financial_score:.2f}점 | **현재 주가:** **<span style='color:#1e90ff;'>{current_price_str}</span>**", unsafe_allow_html=True)

    # --- 2. Gemini 뉴스 분석 실행 및 표시 (신규 추가된 섹션) ---
    st.markdown("---")
    st.markdown("##### 📰 **Gemini AI 기반 실시간 뉴스 요약 및 시장 영향 분석**")
    
    # @st.cache_data 덕분에 종목만 바뀌지 않으면 API를 다시 호출하지 않습니다.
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
    
    # --- 3. 퍼지 시스템 및 목표가/손절가 ---
    buy_p, sell_p, error = run_fuzzy_simulation(fuzzy_style, news_score, investor_score)
    fuzzy_score_100 = buy_p - sell_p if not error else 0

    current_price_numeric = 0
    has_price_targets = False
    try:
        current_price_numeric = int(current_price_str.replace('원', '').replace(',', '').strip())
        target_price, stop_loss_price, target_margin, sl_margin = calculate_price_targets(
            current_price_numeric, financial_score, fuzzy_score_100
        )
        has_price_targets = True
    except (ValueError, NameError):
        pass # 가격 정보가 없으면 계산 스킵

    # --- 결과 출력 레이아웃 (3 컬럼) ---
    col_target, col_sl, col_fuzzy = st.columns(3)

    with col_fuzzy:
        if error:
            st.error(f"퍼지 분석 실패: {error}")
        else:
            if buy_p > 0: st.metric(f"📢 시장 심리 추천", f"매수 {buy_p}%", delta_color="normal")
            elif sell_p > 0: st.metric(f"📢 시장 심리 추천", f"매도 {sell_p}%", delta_color="inverse")
            else: st.metric(f"📢 시장 심리 추천", "보류/중립", delta=None)

    if has_price_targets:
        with col_target:
            st.metric("🎯 목표가", f"{target_price:,}원", f"+{target_margin:.2f}%")
        with col_sl:
            st.metric("🛑 손절가", f"{stop_loss_price:,}원", f"-{sl_margin:.2f}%", delta_color="inverse")
    else:
        with col_target:
            st.warning("주가 정보 미흡으로 목표가/손절가 계산 불가")
            
    st.markdown("---")

    # --- 4. 10가지 핵심 재무 지표 테이블 ---
    st.markdown("##### 🔍 **10가지 핵심 재무 지표 및 투자 성향별 점수** (10점 만점)")
    scores_detail_list = []
    for indicator, weight in weights.items():
        value = company_data.get(indicator, 'N/A')
        is_reverse = indicator in ['PER', 'PBR', '부채비율']
        if isinstance(value, (int, float)):
            score = apply_scoring_rules(
                value, SCORE_CRITERIA.get(indicator), SCORE_POINTS.get(indicator), is_reverse
            )
            score_display = f"{score:.1f}점"
        else:
            score_display = "데이터 없음"
        scores_detail_list.append({
            '재무 지표': indicator,
            '현재 값': f"{value:,.2f}" if isinstance(value, (int, float)) else value,
            '투자 성향 점수': score_display,
            '성향 가중치': f"{weights[indicator]*100:.0f}%"
        })
    st.dataframe(pd.DataFrame(scores_detail_list), use_container_width=True, hide_index=True)
    st.markdown("---")

    # --- 5. 주가 동향, 매수 근거, 차트 ---
    st.markdown("##### 📈 주가 동향 및 매수 적절성 평가") 
    
    history_df = get_historical_prices_naver_by_code(stock_code, pages=3)
    current_price_numeric = int(current_price_str.replace('원', '').replace(',', '').strip()) if current_price_str not in ["코드 없음", "스크래핑 실패/정보 없음", "네트워크 오류/스크래핑 제한", "스크래핑 중 예상치 못한 오류"] else 0
    
    chart_analysis_text, recommendation_color, max_price, min_price, mean_price = analyze_chart_suitability(
        history_df, current_price_numeric
    )
    
    grounds_list, final_opinion = get_comprehensive_buy_grounds(
        financial_score, buy_p, sell_p, chart_analysis_text
    )

    # 최종 의견 하이라이트 박스 (강조 적용)
    enhanced_opinion_html = enhance_final_opinion(final_opinion)
    st.markdown(f"<div style='padding: 20px; border-radius: 10px; background-color: #f0f2f6; border: 3px solid {recommendation_color};'>", unsafe_allow_html=True)
    st.markdown(enhanced_opinion_html, unsafe_allow_html=True)
    st.markdown("</div>", unsafe_allow_html=True)
    
    st.markdown("##### 📌 세부 근거 (3가지 통합 관점):")
    for ground in grounds_list:
        st.markdown(f"- {ground}")
    st.markdown("---")
    
    # --- 6. 차트 시각화 (Altair) ---
    st.markdown("##### 🗓️ 최근 30 거래일 실제 주가 동향")
    
    if not history_df.empty:
        df_to_plot_reset = history_df.reset_index()
        
        # 가격 변동률 메트릭 표시
        if df_to_plot_reset['종가'].iloc[0] != 0:
            start_price = df_to_plot_reset['종가'].iloc[0]
            end_price = df_to_plot_reset['종가'].iloc[-1]
            price_diff = end_price - start_price
            percent_change = (price_diff / start_price) * 100
            st.metric(
                label=f"💰 최근 1달 가격 변동률 ({df_to_plot_reset['날짜'].iloc[0]} 대비)",
                value=f"{end_price:,}원",
                delta=f"{percent_change:+.2f}% ({price_diff:+,}원)"
            )
        
        min_date = df_to_plot_reset['날짜'].min()
        max_date = df_to_plot_reset['날짜'].max()
        
        # 기본 라인 차트
        line_chart = alt.Chart(df_to_plot_reset).mark_line(color='#106c59', strokeWidth=3).encode(
            x=alt.X('날짜', axis=alt.Axis(format='%Y.%m.%d', title='날짜'), scale=alt.Scale(domain=[min_date, max_date])),
            y=alt.Y('종가', title='종가 (원)'),
            tooltip=[alt.Tooltip('날짜', format='%Y.%m.%d'), alt.Tooltip('종가', format=',.0f')]
        ).properties(
            title=f"'{company_name}' 최근 30 거래일 주가 동향"
        )
        
        # 고가/저가 포인트 표시 (Circle)
        max_row = df_to_plot_reset.loc[df_to_plot_reset['종가'].idxmax()]
        min_row = df_to_plot_reset.loc[df_to_plot_reset['종가'].idxmin()]
        high_low_data_points = pd.DataFrame([max_row, min_row])

        high_low_points = alt.Chart(high_low_data_points).mark_circle(size=80, stroke='black', strokeWidth=1).encode(
            x='날짜',
            y='종가',
            color=alt.Color('종가', scale=alt.Scale(domain=[min_price, max_price], range=['blue', 'red']), legend=None),
            tooltip=[alt.Tooltip('날짜', format='%Y.%m.%d', title='날짜'), alt.Tooltip('종가', format=',.0f', title='가격')]
        )
        
        # 고가/저가 텍스트 라벨
        ref_data = pd.DataFrame([
            {'label': f'고가: {max_price:,}원', 'price': max_price, 'color': 'red'},
            {'label': f'저가: {min_price:,}원', 'price': min_price, 'color': 'blue'}
        ])
        ref_texts = alt.Chart(ref_data).mark_text(
            align='right', dx=-5, baseline='middle', fontWeight='bold'
        ).encode(
            x=alt.value('width'),
            y=alt.Y('price', title=''),      
            text='label',
            color=alt.Color('color', scale=None)
        )
        
        final_chart = (line_chart + high_low_points + ref_texts).interactive()
        st.altair_chart(final_chart, use_container_width=True)

    else:
        st.warning(f"**{company_name}**의 종목 코드가 없어 주가 동향 차트를 표시할 수 없습니다.")
    
    # --- 7. 관련 링크 ---
    st.subheader("🔍 관련 정보 사이트")
    if stock_code != 'Unknown':
        naver_finance_url = f"https://finance.naver.com/item/main.naver?code={stock_code}"
        st.markdown(f"* [**{company_name}** 네이버 금융 바로가기 (코드: {stock_code})]({naver_finance_url})")
    
    st.markdown("---")

# ----------------------------------------------------------------------------------
# VIII. Streamlit 메인 함수 (Gemini Client 초기화 로직 추가)
# ----------------------------------------------------------------------------------

def main():
    st.set_page_config(layout="wide")
    st.title("📈 통합 전문가 시스템 기반 기업 분석")
    st.markdown("재무 상태 (가중치 기반)와 시장 심리 (퍼지 논리 기반)를 종합 분석합니다.")
    st.markdown("---")
    
    # [신규 추가] Gemini Client 초기화
    gemini_client = None
    try:
        gemini_client = genai.Client()
    except Exception:
        # Streamlit 앱이 실행되도록 오류를 발생시키지 않고 클라이언트를 None으로 설정합니다.
        st.sidebar.error("❌ Gemini API 키를 찾을 수 없습니다. 뉴스 분석 기능이 비활성화됩니다. 환경 변수(GEMINI_API_KEY)를 확인하세요.")


    df = load_data()
    if df is None:
        return

    company_list = df.index.tolist()
    
    # --- 사이드바 입력 설정 ---
    with st.sidebar:
        st.header("입력 설정")
        
        st.subheader("1. 재무 분석 성향 (Expert System)")
        invest_type = st.radio(
            "재무 분석에 적용할 투자 성향을 선택하세요:",
            ['안정형', '공격형']
        )
        
        st.subheader("2. 시장 심리 입력 (Fuzzy Logic)")
        # 퍼지 시스템 입력을 위한 위젯
        fuzzy_style = st.radio(
            "퍼지 분석에 적용할 투자 기간을 선택하세요:",
            ['단기', '중기', '장기']
        )
        
        # 슬라이더를 사용하여 입력값 범위 제한 및 기본값 설정
        news_score = st.slider(
            '뉴스 감성 점수 (-100:부정 ~ 100:긍정)',
            min_value=-100, max_value=100, value=20, step=1
        )
        
        investor_score = st.slider(
            '투자 심리도 (0:침체 ~ 100:과열)',
            min_value=0, max_value=100, value=50, step=1
        )
        st.info("퍼지 시스템은 선택된 종목과 무관하며, 시장 전체의 심리를 가정합니다.")
        

    # --- 재무 분석: 전체 종목 순위 계산 ---
    # step-1 가중치 설정
    if invest_type == '안정형':
        weights = {k: v[0] for k, v in WEIGHTS.items()}
    else: # 공격형
        weights = {k: v[1] for k, v in WEIGHTS.items()}
    
    # step-2 모든 회사에 대해 점수 계산
    all_scores = []
    for company_name in company_list:
        selected_data = df.loc[company_name]
        total_score = 0
        
        for indicator, weight in weights.items():
            value = selected_data.get(indicator, 0)
            criterion = SCORE_CRITERIA.get(indicator)
            points = SCORE_POINTS.get(indicator)
            
            if criterion and points:
                reverse = indicator in ['PER', 'PBR', '부채비율'] # 낮을수록 좋은 지표들
                score = apply_scoring_rules(value, criterion, points, reverse)      
                weighted_score = score * weight # 최종 점수 계산(가중치*점수)
                total_score += weighted_score
        
        all_scores.append({'기업명': company_name, '최종 점수': round(total_score, 2)})      

    # step-3 순위 표 생성
    rank_df = pd.DataFrame(all_scores).sort_values(by='최종 점수', ascending=False).reset_index(drop=True)
    rank_df.index = np.arange(1, len(rank_df) + 1)
    rank_df = rank_df.rename_axis('순위')
    
    # ----------------------------------------------------------------------
    # 🥇 1. 최고 유망 종목 (재무 순위 1위) 자동 분석
    # ----------------------------------------------------------------------
    if not rank_df.empty:
        best_company_name = rank_df.iloc[0]['기업명']
        best_financial_score = rank_df.iloc[0]['최종 점수']
        best_stock_code = df.loc[best_company_name].get('기업코드', 'Unknown')
        best_company_data = df.loc[best_company_name] # 10가지 지표용 데이터
        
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
            company_data=best_company_data, # 10가지 지표 데이터 전달
            weights=weights,               # 가중치 데이터 전달
            gemini_client=gemini_client,   # [추가] Gemini Client 전달
            is_best_stock=True
        )

    else:
        st.error("분석할 종목 데이터가 없습니다. CSV 파일과 로딩 설정을 확인해주세요.")
    
    # ----------------------------------------------------------------------
    # 📋 2. 개별 종목 상세 분석 (사용자 선택)
    # ----------------------------------------------------------------------
    st.header("📋 개별 종목 상세 분석 (사용자 선택)")
    
    default_company = rank_df.iloc[0]['기업명'] if not rank_df.empty else company_list[0]
    default_index = company_list.index(default_company)
    
    company_name_to_inspect = st.selectbox(
        "분석할 회사를 선택하세요:",
        company_list,
        index=default_index,
        key='company_select'
    )

    if company_name_to_inspect:
        selected_financial_score = rank_df[rank_df['기업명'] == company_name_to_inspect]['최종 점수'].iloc[0]
        selected_stock_code = df.loc[company_name_to_inspect].get('기업코드', 'Unknown')
        selected_company_data = df.loc[company_name_to_inspect] # 10가지 지표용 데이터

        render_stock_analysis(
            company_name=company_name_to_inspect,
            financial_score=selected_financial_score,
            stock_code=selected_stock_code,
            invest_type=invest_type,
            fuzzy_style=fuzzy_style,
            news_score=news_score,
            investor_score=investor_score,
            company_data=selected_company_data, # 10가지 지표 데이터 전달
            weights=weights,                     # 가중치 데이터 전달
            gemini_client=gemini_client,         # [추가] Gemini Client 전달
            is_best_stock=False
        )

    
    # ----------------------------------------------------------------------
    # 📊 '전체 종목 순위' 테이블
    # ----------------------------------------------------------------------
    st.markdown("---")
    st.header(f"📊 '{invest_type}' 성향 기반 전체 종목 순위 (재무 분석)")
    st.dataframe(rank_df, use_container_width=True)


if __name__ == "__main__":
    main()


# ------------------------------
# Streamlit 페이지 설정
# ------------------------------
st.set_page_config(page_title="시장 불확실성 예측", layout="centered")
st.title("📈 시장 불확실성 예측")
st.caption("환율, 금리, 달러 인덱스, 공포지수, GDP 성장률을 기반으로 실시간 시장 불확실성을 예측합니다.")

# ------------------------------
# 1) 데이터 수집 함수 (최신 가격을 우선적으로 가져오도록 로직 강화)
# ------------------------------
@st.cache_data(ttl=300)  # 캐싱 시간을 5분(300초)으로 단축
def get_market_data():
    data = {}
    
    # ----------------------------------------------------
    # 데이터 수집 헬퍼 함수
    # ----------------------------------------------------
    def fetch_yfinance_data(ticker_symbol, fallback_value, scale=1.0):
        try:
            ticker = yf.Ticker(ticker_symbol)
            
            # 1. info를 통해 최신 가격 (regularMarketPrice) 시도
            latest_price = ticker.info.get('regularMarketPrice')
            if latest_price:
                return round(latest_price / scale, 2)
            
            # 2. info에 가격이 없으면 history (최근 종가) 시도
            fx = ticker.history(period="1d")
            if not fx.empty:
                return round(fx["Close"].iloc[-1] / scale, 2)
                
        except Exception:
            # 3. 모든 시도 실패 시 기본값 사용
            pass
        
        return fallback_value

    # ----------------------------------------------------
    # USD/KRW (환율)
    # ----------------------------------------------------
    data["USD_KRW"] = fetch_yfinance_data("USDKRW=X", fallback_value=1300)

    # ----------------------------------------------------
    # DXY (달러 인덱스)
    # ----------------------------------------------------
    data["DXY"] = fetch_yfinance_data("DX-Y.NYB", fallback_value=102)

    # ----------------------------------------------------
    # VIX (공포지수)
    # ----------------------------------------------------
    data["VIX"] = fetch_yfinance_data("^VIX", fallback_value=20)

    # ----------------------------------------------------
    # Interest Rate (미국 10년물 금리) - 10으로 나누는 로직 적용
    # ----------------------------------------------------
    data["Interest_Rate"] = fetch_yfinance_data("^TNX", fallback_value=3, scale=10.0)

    # GDP Growth (대한민국 2024년 최신 전망치 2.2%로 수정)
    data["GDP_Growth"] = 2.2  
    
    return data

# ------------------------------
# 2) 지표 범주화
# ------------------------------
def categorize(value, thresholds):
    if value < thresholds[0]:
        return "Low"
    elif value < thresholds[1]:
        return "Medium"
    else:
        return "High"

# ------------------------------
# 3) 베이지안 네트워크 구성 (원래 구조 유지)
# ------------------------------
def build_model():
    model = DiscreteBayesianNetwork([
        ("Interest_Rate", "Market_Uncertainty"),
        ("USD_KRW", "Market_Uncertainty"),
        ("DXY", "Market_Uncertainty"),
        ("VIX", "Market_Uncertainty"),
        ("GDP_Growth", "Market_Uncertainty")
    ])
    return model

# ------------------------------
# 학습용 샘플 데이터 생성 — High 비율 확보 & DXY 포함
# ------------------------------
def generate_sample_data(n=2000):
    np.random.seed(0)
    data = pd.DataFrame({
        "Interest_Rate": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
        "USD_KRW": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
        "DXY": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
        "VIX": np.random.choice(["Low", "Medium", "High"], n, p=[0.33, 0.34, 0.33]),
        "GDP_Growth": np.random.choice(["Low", "Medium", "High"], n, p=[0.30, 0.40, 0.30])
    })

    def uncertainty(row):
        # 모든 위험 지표에 대해 동일 가중치(1~3)
        score = 0
        score += {"Low": 1, "Medium": 2, "High": 3}[row["Interest_Rate"]]
        score += {"Low": 1, "Medium": 2, "High": 3}[row["USD_KRW"]]
        score += {"Low": 1, "Medium": 2, "High": 3}[row["DXY"]]
        score += {"Low": 1, "Medium": 2, "High": 3}[row["VIX"]]

        # GDP는 불확실성을 약간 낮춰주는 역할로 약하게 반영 (너무 강하지 않게)
        score -= {"Low": 1, "Medium": 0, "High": 0}[row["GDP_Growth"]]

        # 임계값을 현실적으로 조정 — High가 충분히 생기도록
        if score >= 9:
            return "High"
        elif score >= 6:
            return "Medium"
        else:
            return "Low"

    data["Market_Uncertainty"] = data.apply(uncertainty, axis=1)
    return data

# ------------------------------
# Streamlit UI
# ------------------------------
market = get_market_data()

# 데이터 요약
col1, col2, col3 = st.columns(3)
col1.metric("💵 환율 (USD/KRW)", f"{market['USD_KRW']}")
col2.metric("💰 금리 (10Y)", f"{market['Interest_Rate']}%")
col3.metric("💹 달러 인덱스 (DXY)", f"{market['DXY']}")

col4, col5 = st.columns(2)
col4.metric("📉 공포지수 (VIX)", f"{market['VIX']}")
col5.metric("🌏 GDP 성장률", f"{market['GDP_Growth']}%")

st.markdown("---")

# ------------------------------
# 예측 수행
# ------------------------------
data = generate_sample_data()
model = build_model()

# BayesianEstimator를 사용하여 학습
model.fit(data, estimator=BayesianEstimator, prior_type='dirichlet', pseudo_counts=1)

infer = VariableElimination(model)

evidence = {
    # 금리: 3% 미만 Low, 3%~5% Medium, 5% 초과 High
    "Interest_Rate": categorize(market["Interest_Rate"], [3, 5]),
    # 환율: 1250원 미만 Low, 1250원~1350원 Medium, 1350원 초과 High
    "USD_KRW": categorize(market["USD_KRW"], [1250, 1350]),
    # DXY: 100 미만 Low, 100~106 Medium, 106 초과 High
    "DXY": categorize(market["DXY"], [100, 106]),
    # VIX: 15 미만 Low, 15~25 Medium, 25 초과 High
    "VIX": categorize(market["VIX"], [15, 25]),
    # GDP: 1.5% 미만 Low, 1.5%~3% Medium, 3% 초과 High
    "GDP_Growth": categorize(market["GDP_Growth"], [1.5, 3])
}

# 안전한 쿼리 및 확률 추출
result = infer.query(variables=["Market_Uncertainty"], evidence=evidence)

# result.state_names["Market_Uncertainty"]와 result.values를 매칭해서 dict로 가져오기
probs = dict(zip(result.state_names["Market_Uncertainty"], result.values))
high_prob = probs.get("High", 0) * 100

# ------------------------------
# 시각화
# ------------------------------
fig = go.Figure(go.Indicator(
    mode="gauge+number",
    value=high_prob,
    title={"text": "시장 불확실성 (High 확률 %)"},
    gauge={
        "axis": {"range": [0, 100]},
        "bar": {"color": "#E74C3C"},
        "steps": [
            {"range": [0, 33], "color": "#2ECC71"}, # Low
            {"range": [33, 66], "color": "#F1C40F"}, # Medium
            {"range": [66, 100], "color": "#E74C3C"} # High
        ]
    }
))
st.plotly_chart(fig, use_container_width=True)

st.markdown("---")
st.caption("💡 모델은 확률적 판단을 기반으로 하며, 실제 시장 변동성과 차이가 있을 수 있습니다.")