import streamlit as st
import pandas as pd
import numpy as np
import unicodedata

# 1. 데이터 불러오기 (Streamlit 환경에 맞게 캐싱 적용)
@st.cache_data
def load_data(file_name="samsung_group_financials_2023_2024.csv"):
    """CSV 파일을 읽어와 데이터프레임으로 반환합니다."""
    try:
        # 인코딩 오류 방지 (cp949로 시도)
        df = pd.read_csv(file_name, encoding='cp949') 
        
        # 파일 경로가 실제 환경에서 접근 가능한지 확인 후 사용
        # st.code("pd.read_csv(file_name, encoding='cp949')") # 디버깅용
        
        df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0]) # 종목 코드 제거
        df = df.set_index('기업명')
        return df
    except FileNotFoundError:
        st.error(f"오류: 파일 '{file_name}'을 찾을 수 없습니다. 파일을 같은 디렉토리에 두었는지 확인해주세요.")
        return None
    except Exception as e:
        # cp949가 실패하면 utf-8로 다시 시도 (안정성 확보)
        try:
            df = pd.read_csv(file_name, encoding='utf-8')
            df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0])
            df = df.set_index('기업명')
            return df
        except Exception as e_utf8:
            st.error(f"데이터 로딩 중 치명적 오류 발생: {e} / {e_utf8}")
            return None

# 2. 투자 성향별 가중치 설정
WEIGHTS = {
    'PER': (0.03, 0.1), '매출액 증가율': (0.05, 0.15),
    '영업이익 증가율': (0.05, 0.15), '영업이익률': (0.15, 0.1),
    '매출총이익률': (0.1, 0.1), '부채비율': (0.15, 0.05), 
    '유동비율': (0.1, 0.05), 'PBR': (0.02, 0.1),
    'ROE': (0.2, 0.15), 'OCF/순이익': (0.15, 0.05)
}

# 3. 지표별 점수 부여 기준 (Threshold) 설정
SCORE_CRITERIA = {
    '매출액 증가율': (20, 10, 5, 0), '영업이익 증가율': (25, 10, 0, -10),
    '영업이익률': (15, 10, 5, 0), '매출총이익률': (40, 30, 20, 10),   
    '유동비율': (200, 150, 100, 80), 'ROE': (20, 15, 10, 5),            
    'OCF/순이익': (1.5, 1.2, 0.8, 0.5), 'PER': (8, 13, 19, 25),             
    'PBR': (0.7, 1.1, 1.6, 2.0), '부채비율': (50, 100, 150, 200)
}

# 4. 지표별 단계별 부여 점수 설정
SCORE_POINTS = {
    '매출액 증가율': (10, 8, 6, 4), '영업이익 증가율': (10, 8, 5, 0),
    '영업이익률': (10, 8, 5, 2), '매출총이익률': (10, 8, 5, 3),
    '유동비율': (10, 8, 5, 3), 'ROE': (10, 8, 6, 4),
    'OCF/순이익': (10, 8, 6, 4), 'PER': (10, 8, 5, 3),
    'PBR': (10, 8, 5, 3), '부채비율': (10, 8, 6, 3),
}


def calculate_score(value, criterion, points, reverse=False):
    """단일 지표 값을 기반으로 단계별 점수를 반환합니다."""
    if len(criterion) != 4 or len(points) != 4:
        return 0 
        
    c4, c3, c2, c1 = criterion
    p4, p3, p2, p1 = points

    if not reverse: # 높을수록 좋음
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

    else: # 낮을수록 좋음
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

# (Streamlit에서는 이 함수가 필요 없지만, 기존 로직 유지를 위해 남겨둡니다.)
def get_display_width(text):
    """한글/영문 혼합 문자열의 출력 너비를 계산합니다."""
    width = 0
    for char in text:
        if unicodedata.east_asian_width(char) in ('W', 'F'):
            width += 2
        else:
            width += 1
    return width

# ==============================================================================
# 5. Streamlit 앱 실행 함수
# ==============================================================================

def main():
    st.set_page_config(layout="wide")
    st.title("📈 투자 성향 기반 기업 재무 분석 시스템")
    st.markdown("---")

    df = load_data()
    if df is None:
        return

    company_list = df.index.tolist()

    # 사이드바에서 사용자 입력 받기
    with st.sidebar:
        st.header("입력 설정")
        
        # 5.1 회사 선택
        company_name = st.selectbox(
            "분석할 회사를 선택하세요:",
            company_list
        )

        # 5.2 투자 성향 선택
        invest_type = st.radio(
            "투자 성향을 선택하세요:",
            ['안전형', '공격형']
        )
        st.markdown("---")

    if not company_name:
        st.info("분석할 회사를 선택해주세요.")
        return

    # 6. 가중치 설정
    if invest_type == '안전형':
        weights = {k: v[0] for k, v in WEIGHTS.items()}
    else: # 공격형
        weights = {k: v[1] for k, v in WEIGHTS.items()}

    # 7. 총점 계산 및 상세 분석
    selected_data = df.loc[company_name]
    total_score = 0
    scores_detail_list = [] # pandas DataFrame 생성을 위한 리스트

    for indicator, weight in weights.items():
        if weight == 0:
            continue

        value = selected_data[indicator]
        criterion = SCORE_CRITERIA.get(indicator)
        points = SCORE_POINTS.get(indicator)
        
        if criterion is None or points is None:
            continue

        reverse = indicator in ['PER', 'PBR', '부채비율']
        score = calculate_score(value, criterion, points, reverse)
        weighted_score = score * weight

        total_score += weighted_score
        
        scores_detail_list.append({
            '지표': indicator,
            '값': f"{value:.2f}",
            '점수': score,
            '가중치': f"{weight:.2f}",
            '가중 점수': f"{weighted_score:.2f}"
        })

    final_score = round(total_score, 2)
    scores_df = pd.DataFrame(scores_detail_list)
    scores_df = scores_df.set_index('지표')

    # 8. 결과 출력 (Streamlit UI)

    st.header(f"📊 {company_name} 분석 결과")
    st.subheader(f"선택 성향: {invest_type}")

    # 총점에 따른 최종 평가 메시지 결정
    if final_score >= 9: 
        recommendation = "적극매수."
        grade = "A"
        color = "green"
    elif final_score >= 8: 
        recommendation = "매수."
        grade = "B"
        color = "lightgreen"
    elif final_score >= 6: 
        recommendation = "유지."
        grade = "C"
        color = "orange"
    elif final_score >= 5:
        recommendation = "부분매도 or 유지."
        grade = "D"
        color = "yellow"
    elif final_score >= 4:
        recommendation = "부분매도."
        grade = "E"
        color = "red"
    else :
        recommendation = "전량매도."
        grade = "F"
        color = "darkred"

    # 최종 결과 카드
    col1, col2, col3 = st.columns(3)
    with col1:
        st.metric("최종 점수 (10점 만점)", f"{final_score}점")
    with col2:
        st.markdown(f"**평가 등급:**")
        st.markdown(f"<h1 style='text-align: center; color: {color};'>{grade}</h1>", unsafe_allow_html=True)
    with col3:
        st.success(f"**최종 의견:**{company_name}은(는) **{recommendation}**")
    
    st.markdown("---")

    # 상세 분석 결과 표 출력 (Streamlit의 data_editor 사용)
    st.subheader("📋 상세 지표별 분석")
    st.dataframe(scores_df, use_container_width=True)


if __name__ == "__main__":
    main()