# 전문가 시스템을 활용해서 재무상태 분석하고 개별종목 투자성향에 따라 추천순위를 나타내는 프로그램이다 
# 지식 베이스 - 재무 지표별 가중치, 점수 부여 규칙,기업의 재무제표 

import streamlit as st      #웹 앱 개발에 이용하는 라이브러리
import pandas as pd         # 데이터처리
import numpy as np          # 수치 계산

# 1. 지식베이스에서 데이터를 가져오는 코드들
@st.cache_data
def load_data(file_name="samsung_group_financials_2023_2024.csv"):
    """CSV 파일을 읽어와 데이터프레임으로 반환합니다. 인코딩 에러 방지 포함."""
# csv 파일 읽어올때 인코딩 오류 방지를 위해 cp949->utf-8 순으로 시도
    try:
        df = pd.read_csv(file_name, encoding='cp949') 
    except Exception:
        # cp949 실패 시 utf-8로 재시도
        try:
            df = pd.read_csv(file_name, encoding='utf-8')
        except Exception as e_final:        # 파일을 위의 두가지로 읽을 수 없을때
            st.error(f"데이터 로딩 중 오류 발생: 파일을 cp949와 utf-8로 읽을 수 없습니다. ({e_final})")
            return None
            
    df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0])  # csv파일에서 추출하고자 하는 부분만 추출하고 싶을때 
                                                                # 여기서는 기업코드를 제외하고 기업이름만 추출하였다
    df = df.set_index('기업명')     # 데이터의 인덱스로 설정 (삼성전자,삼성SDS..)
    return df


# 지식베이스 - (1) 투자 성향별 가중치 설정 (가중치는 안전형과 공격형으로 구분)
WEIGHTS = {
    'PER': (0.03, 0.1), '매출액 증가율': (0.05, 0.15),
    '영업이익 증가율': (0.05, 0.15), '영업이익률': (0.15, 0.1),
    '매출총이익률': (0.1, 0.1), '부채비율': (0.15, 0.05), 
    '유동비율': (0.1, 0.05), 'PBR': (0.02, 0.1),
    'ROE': (0.2, 0.15), 'OCF/순이익': (0.15, 0.05)
}

# 지식베이스 - (2) 지표별 점수 부여 기준 (점수를 나누는 기준을 정하는 과정,조건)
SCORE_CRITERIA = {
    '매출액 증가율': (20, 10, 5, 0), '영업이익 증가율': (25, 10, 0, -10),
    '영업이익률': (15, 10, 5, 0), '매출총이익률': (40, 30, 20, 10),   
    '유동비율': (200, 150, 100, 80), 'ROE': (20, 15, 10, 5),          
    'OCF/순이익': (1.5, 1.2, 0.8, 0.5), 'PER': (8, 13, 19, 25),          
    'PBR': (0.7, 1.1, 1.6, 2.0), '부채비율': (50, 100, 150, 200)
}

# 지식베이스 - (3) 지표 단계별 부여 점수 (각 기준마다 부여되는 점수 틀,결과)
SCORE_POINTS = {
    '매출액 증가율': (10, 8, 6, 4), '영업이익 증가율': (10, 8, 5, 0),
    '영업이익률': (10, 8, 5, 2), '매출총이익률': (10, 8, 5, 3),
    '유동비율': (10, 8, 5, 3), 'ROE': (10, 8, 6, 4),
    'OCF/순이익': (10, 8, 6, 4), 'PER': (10, 8, 5, 3),
    'PBR': (10, 8, 5, 3), '부채비율': (10, 8, 6, 3),
}



# 전문가 시스템- 추론 엔진 (Inference Engine) 부분
# 전에 지식베이스에서 추출한 데이터들로부터 실제 데이터(csv)파일에 존재하는 각 기업마다 분석하여 총점을 계산하는 함수

def apply_scoring_rules(value, criterion, points, reverse=False):
    """
    IF-THEN 규칙을 적용하여 지표 값에 따른 점수를 반환합니다. (추론 엔진)
    """
    if len(criterion) != 4 or len(points) != 4: # 현재 4가지 조건값에 따라 주어진 값을 분류하기에 
        return 0 
        
    c4, c3, c2, c1 = criterion  #기준 값(조건)
    p4, p3, p2, p1 = points     #부여되는 점수(결과)

    if not reverse: # 높을수록 좋은 지표들-(매출액 증가율,ROE 등)
        if value > c4:
            return p4
        elif value > c3:
            return p3
        elif value > c2:
            return p2
        elif value > c1:
            return p1
        else: 
            return 0 

    else: # 낮을수록 좋은 지표들 -(PER,PBR,부채비율)
        if value <= c4:
            return p4
        elif value <= c3:
            return p3
        elif value <= c2:
            return p2
        elif value <= c1:
            return p1
        else: 
            return 0
def main():         # streamlit을 실행하는 메인함수
    st.set_page_config(layout="wide")   # 페이지 레이아웃 넓게 설정
    st.title("📈 전문가 시스템 기반 기업 재무 분석") #제목 설정
    st.markdown("---")

    df = load_data()        #위에서 만든 CSV 불러오는 함수 실행
    if df is None:
        return

    company_list = df.index.tolist()       # 기업명이 저장됨
    with st.sidebar:
        st.header("입력 설정")          # 안정형,공격형 구분하기위한 사이드바 설정
        
        invest_type = st.radio(
            "투자 성향을 선택하세요:",
            ['안정형', '공격형']
        )
    st.header(f"📊 '{invest_type}' 성향 기반 전체 종목 순위")   #최종목표인 투자 최적 종목 공표를 위해 head 설정 

    # 위에서 데이터는 받아올 준비가 완료되었기에 실제 회사마다 정보를 계산한다  
    # step-1 가중치 설정 (안정형과 공격형 구분)
    if invest_type == '안정형':
        weights = {k: v[0] for k, v in WEIGHTS.items()}
    else:                                               # 공격형
        weights = {k: v[1] for k, v in WEIGHTS.items()}
    
    # step-2 모든 회사에 대해 점수 계산 (지표별 점수 계산 및 가중 점수 합산하는 과정)
    all_scores = []
    for company_name in company_list:       # 회사 하나하나 총점계산
        selected_data = df.loc[company_name]
        total_score = 0
        
        for indicator, weight in weights.items():       #weight 에는 가중치 저장
            value = selected_data.get(indicator, 0)     #indicator 에는 지표이름(ROE,PER...)
            criterion = SCORE_CRITERIA.get(indicator)
            points = SCORE_POINTS.get(indicator)
            
            if criterion and points:
                reverse = indicator in ['PER', 'PBR', '부채비율'] #낮을수록 좋은 지표들
                score = apply_scoring_rules(value, criterion, points, reverse) 
                weighted_score = score * weight     #최종 점수 계산(가중치*점수)
                total_score += weighted_score
        
        all_scores.append({'기업명': company_name, '최종 점수': round(total_score, 2)}) 

    # step-3 순위 표 출력
    rank_df = pd.DataFrame(all_scores).sort_values(by='최종 점수', ascending=False)
    rank_df.index = np.arange(1, len(rank_df) + 1)
    st.dataframe(rank_df, use_container_width=True)
    st.markdown("---")
    # 회사별로 도출된 점수 순서대로 출력
    # 개별 종목 상세 분석 틀을 메인 화면으로 이동
    st.header("📋 개별 종목 상세 분석")
    
    company_name_to_inspect = st.selectbox(         # 사용자에게 분석할 회사를 선택하도록 하기
        "상세 분석할 회사를 선택하세요:",
        company_list
    )

    if not company_name_to_inspect:
        st.info("상세 분석할 회사를 선택해주세요.")
        return

    # 선택된 회사에 대한 상세 분석 (최종점수와 각 지표별 점수,가중치,가중 점수를 기록)
    selected_data = df.loc[company_name_to_inspect]
    total_score = 0
    scores_detail_list = []

    for indicator, weight in weights.items():           #weight 에는 가중치 저장되어있다
        value = selected_data.get(indicator, 0)         #indicator 에는 지표이름(ROE,PER...)
        criterion = SCORE_CRITERIA.get(indicator)       #기준
        points = SCORE_POINTS.get(indicator)            #점수
        
        if criterion and points:
            reverse = indicator in ['PER', 'PBR', '부채비율']
            score = apply_scoring_rules(value, criterion, points, reverse) 
            weighted_score = score * weight
            total_score += weighted_score
            
            #(최종점수와 각 지표별 점수,가중치,가중 점수를 기록)
            scores_detail_list.append({
                '지표': indicator,
                '값': f"{value:.2f}",
                '점수': score,
                '가중치': f"{weight:.2f}",
                '가중 점수': f"{weighted_score:.2f}"
            })

    final_score = round(total_score, 2)         
    scores_df = pd.DataFrame(scores_detail_list).set_index('지표')  #최종 출력할 데이터틀을 준비하는 과정
    
    # 최종 등급 규칙 적용 -(IF - THEN 규칙을 적용해서 평가등급과 최종의견 도출해내는 과정)
    recommendation, grade, color = "", "", ""
    if final_score >= 9: recommendation, grade, color = "적극매수.", "A", "green"
    elif final_score >= 8: recommendation, grade, color = "매수.", "B", "lightgreen"
    elif final_score >= 6: recommendation, grade, color = "유지.", "C", "orange"
    elif final_score >= 5: recommendation, grade, color = "부분매도 or 유지.", "D", "yellow"
    elif final_score >= 4: recommendation, grade, color = "부분매도.", "E", "red"
    else: recommendation, grade, color = "전량매도.", "F", "darkred"

    # 상세 결과 출력 - ( 최종점수와 등급,의견을 보기좋게 시각화)
    st.subheader(f"'{company_name_to_inspect}' 분석 결과 (선택 성향: {invest_type})")
    col1, col2, col3 = st.columns(3)
    with col1:
        st.metric("최종 점수 (10점 만점)", f"{final_score}점")
    with col2:
        st.markdown(f"**평가 등급:**")
        st.markdown(f"<h1 style='text-align: center; color: {color};'>{grade}</h1>", unsafe_allow_html=True)
    with col3:
        st.success(f"**최종 의견:** {recommendation}")
    

    
    st.markdown("---")
    st.subheader("상세 지표별 분석 (규칙 적용 결과)")
    st.dataframe(scores_df, use_container_width=True)   #scores_df (지표별 상세 분석 테이블)출력해서 해당 점수가 계산된 이유를 알수있게 하였다


if __name__ == "__main__":          # 파이썬이 직접 실행 or import 되었는지 확인하는 과정
    main()