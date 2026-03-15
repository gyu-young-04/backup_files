import streamlit as st
import pandas as pd
import numpy as np
# unicodedata는 Streamlit의 데이터프레임/테이블 출력에서는 정렬 문제가 없으므로 제거했습니다.

# 1. 데이터 불러오기 (Streamlit 환경에 맞게 캐싱 적용)
@st.cache_data
def load_data(file_name="samsung_group_financials_2023_2024.csv"):
    """CSV 파일을 읽어와 데이터프레임으로 반환합니다. 인코딩 에러 방지 포함."""
    try:
        df = pd.read_csv(file_name, encoding='cp949') 
    except Exception:
        # cp949 실패 시 utf-8로 재시도
        try:
            df = pd.read_csv(file_name, encoding='utf-8')
        except Exception as e_final:
            st.error(f"데이터 로딩 중 오류 발생: 파일을 cp949와 utf-8로 읽을 수 없습니다. ({e_final})")
            return None
        
    df['기업명'] = df['기업명'].apply(lambda x: x.split(' (')[0])
    df = df.set_index('기업명')
    return df

# 2. 투자 성향별 가중치 설정 (가중치: 지식 베이스의 일부)
WEIGHTS = {
    'PER': (0.03, 0.1), '매출액 증가율': (0.05, 0.15),
    '영업이익 증가율': (0.05, 0.15), '영업이익률': (0.15, 0.1),
    '매출총이익률': (0.1, 0.1), '부채비율': (0.15, 0.05), 
    '유동비율': (0.1, 0.05), 'PBR': (0.02, 0.1),
    'ROE': (0.2, 0.15), 'OCF/순이익': (0.15, 0.05)
}

# 3. 지표별 점수 부여 기준 (규칙의 조건 부분)
SCORE_CRITERIA = {
    '매출액 증가율': (20, 10, 5, 0), '영업이익 증가율': (25, 10, 0, -10),
    '영업이익률': (15, 10, 5, 0), '매출총이익률': (40, 30, 20, 10),   
    '유동비율': (200, 150, 100, 80), 'ROE': (20, 15, 10, 5),            
    'OCF/순이익': (1.5, 1.2, 0.8, 0.5), 'PER': (8, 13, 19, 25),             
    'PBR': (0.7, 1.1, 1.6, 2.0), '부채비율': (50, 100, 150, 200)
}

# 4. 지표별 단계별 부여 점수 (규칙의 결과 부분)
SCORE_POINTS = {
    '매출액 증가율': (10, 8, 6, 4), '영업이익 증가율': (10, 8, 5, 0),
    '영업이익률': (10, 8, 5, 2), '매출총이익률': (10, 8, 5, 3),
    '유동비율': (10, 8, 5, 3), 'ROE': (10, 8, 6, 4),
    'OCF/순이익': (10, 8, 6, 4), 'PER': (10, 8, 5, 3),
    'PBR': (10, 8, 5, 3), '부채비율': (10, 8, 6, 3),
}

# ==============================================================================
# 전문가 시스템: 추론 엔진 (Inference Engine) 부분
# ==============================================================================

def apply_scoring_rules(value, criterion, points, reverse=False):
    """
    IF-THEN 규칙을 적용하여 지표 값에 따른 점수를 반환합니다. (추론 엔진)
    """
    if len(criterion) != 4 or len(points) != 4:
        return 0 
        
    c4, c3, c2, c1 = criterion
    p4, p3, p2, p1 = points

    if not reverse: # 높을수록 좋음: IF (Value > C) THEN (Score is P)
        if value > c4:
            return p4
        elif value > c3:
            return p3
        elif value > c2:
            return p2
        elif value > c1:
            return p1
        else: # IF (Value <= C1) THEN (Score is 0)
            return 0 

    else: # 낮을수록 좋음: IF (Value <= C) THEN (Score is P)
        if value <= c4:
            return p4
        elif value <= c3:
            return p3
        elif value <= c2:
            return p2
        elif value <= c1:
            return p1
        else: # IF (Value > C1) THEN (Score is 0)
            return 0

# ==============================================================================
# 전문가 시스템: 지식 베이스(규칙) 문서화 함수
# ==============================================================================

def get_rule_documentation(criteria, points, indicator, reverse=False):
    """지표별 규칙을 IF-THEN 형식의 문자열로 반환합니다."""
    
    c4, c3, c2, c1 = criteria
    p4, p3, p2, p1 = points
    
    rules = []
    
    if not reverse: # 높을수록 좋음 (>)
        op = ">"
        rules.append(f"IF **{indicator}** {op} {c4} THEN **{p4}점** 부여")
        rules.append(f"IF **{indicator}** {op} {c3} THEN **{p3}점** 부여")
        rules.append(f"IF **{indicator}** {op} {c2} THEN **{p2}점** 부여")
        rules.append(f"IF **{indicator}** {op} {c1} THEN **{p1}점** 부여")
        rules.append(f"ELSE (모든 조건 미달 시) **0점** 부여")
    else: # 낮을수록 좋음 (<=)
        op = "<="
        rules.append(f"IF **{indicator}** {op} {c4} THEN **{p4}점** 부여")
        rules.append(f"IF **{indicator}** {op} {c3} THEN **{p3}점** 부여")
        rules.append(f"IF **{indicator}** {op} {c2} THEN **{p2}점** 부여")
        rules.append(f"IF **{indicator}** {op} {c1} THEN **{p1}점** 부여")
        rules.append(f"ELSE (모든 조건 초과 시) **0점** 부여")
        
    return "\n".join(rules)

# ==============================================================================
# Streamlit 앱 실행 함수
# ==============================================================================

def main():
    st.set_page_config(layout="wide")
    st.title("📈 전문가 시스템 기반 기업 재무 분석")
    st.markdown("---")

    df = load_data()
    if df is None:
        return

    company_list = df.index.tolist()

    # 사이드바에서 사용자 입력 받기
    with st.sidebar:
        st.header("입력 설정")
        
        company_name = st.selectbox(
            "분석할 회사를 선택하세요:",
            company_list
        )

        invest_type = st.radio(
            "투자 성향을 선택하세요:",
            ['안전형', '공격형']
        )
        st.markdown("---")
        
        # 규칙 표시 버튼
        if st.button("🚨 전문가 시스템 규칙 확인 (지식 베이스)"):
            st.session_state.show_rules = not st.session_state.get('show_rules', False)
        
    if not company_name:
        st.info("분석할 회사를 선택해주세요.")
        return

    # 6. 가중치 설정
    if invest_type == '안전형':
        weights = {k: v[0] for k, v in WEIGHTS.items()}
    else:
        weights = {k: v[1] for k, v in WEIGHTS.items()}

    # 7. 총점 계산 및 상세 분석
    selected_data = df.loc[company_name]
    total_score = 0
    scores_detail_list = []

    for indicator, weight in weights.items():
        if weight == 0:
            continue

        value = selected_data[indicator]
        criterion = SCORE_CRITERIA.get(indicator)
        points = SCORE_POINTS.get(indicator)
        
        if criterion is None or points is None:
            continue

        reverse = indicator in ['PER', 'PBR', '부채비율']
        
        # 추론 엔진 적용
        score = apply_scoring_rules(value, criterion, points, reverse) 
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
    scores_df = pd.DataFrame(scores_detail_list).set_index('지표')
    
    # ==============================================================================
    # 최종 권고 등급 규칙 적용 (Rule-Based Grading)
    # ==============================================================================
    
    recommendation, grade, color = "", "", ""
    
    # Rule 1: IF final_score >= 9 THEN recommendation = "적극매수", grade = "A"
    if final_score >= 9: 
        recommendation = "적극매수."
        grade = "A"
        color = "green"
    # Rule 2: IF final_score >= 8 THEN recommendation = "매수", grade = "B"
    elif final_score >= 8: 
        recommendation = "매수."
        grade = "B"
        color = "lightgreen"
    # Rule 3: IF final_score >= 6 THEN recommendation = "유지", grade = "C"
    elif final_score >= 6: 
        recommendation = "유지."
        grade = "C"
        color = "orange"
    # Rule 4: IF final_score >= 5 THEN recommendation = "부분매도 or 유지", grade = "D"
    elif final_score >= 5:
        recommendation = "부분매도 or 유지."
        grade = "D"
        color = "yellow"
    # Rule 5: IF final_score >= 4 THEN recommendation = "부분매도", grade = "E"
    elif final_score >= 4:
        recommendation = "부분매도."
        grade = "E"
        color = "red"
    # Rule 6: ELSE (final_score < 4) THEN recommendation = "전량매도", grade = "F"
    else :
        recommendation = "전량매도."
        grade = "F"
        color = "darkred"

    # 8. 결과 출력 (Streamlit UI)

    st.header(f"📊 {company_name} 분석 결과")
    st.subheader(f"선택 성향: {invest_type}")

    col1, col2, col3 = st.columns(3)
    with col1:
        st.metric("최종 점수 (10점 만점)", f"{final_score}점")
    with col2:
        st.markdown(f"**평가 등급:**")
        st.markdown(f"<h1 style='text-align: center; color: {color};'>{grade}</h1>", unsafe_allow_html=True)
    with col3:
        st.success(f"**최종 의견:** {company_name}은(는) **{recommendation}**")
    
    st.markdown("---")

    # 상세 분석 결과 표 출력
    st.subheader("📋 상세 지표별 분석 (규칙 적용 결과)")
    st.dataframe(scores_df, use_container_width=True)
    
    # 규칙 문서화 섹션
    if st.session_state.get('show_rules', False):
        st.header("📜 전문가 시스템 규칙 (지식 베이스)")
        st.markdown("이 시스템은 아래 규칙과 가중치를 기반으로 점수를 부여합니다.")
        
        # 탭을 이용해 규칙 분류
        tab1, tab2 = st.tabs(["지표별 점수 부여 규칙", "최종 권고 등급 규칙"])
        
        with tab1:
            st.subheader("1. 지표별 점수 부여 규칙 (IF-THEN)")
            for indicator in WEIGHTS.keys():
                st.markdown(f"#### 📌 {indicator} (가중치: 안전형 {WEIGHTS[indicator][0]}, 공격형 {WEIGHTS[indicator][1]})")
                
                criteria = SCORE_CRITERIA.get(indicator)
                points = SCORE_POINTS.get(indicator)
                reverse = indicator in ['PER', 'PBR', '부채비율']

                if criteria and points:
                    rules_text = get_rule_documentation(criteria, points, indicator, reverse)
                    st.code(rules_text, language='python')
                else:
                    st.warning("규칙을 찾을 수 없습니다.")

        with tab2:
            st.subheader("2. 최종 권고 등급 규칙 (IF-THEN)")
            final_rules = """
IF 최종 점수 >= 9.0 THEN 등급은 'A', 권고는 '적극매수.'
ELSE IF 최종 점수 >= 8.0 THEN 등급은 'B', 권고는 '매수.'
ELSE IF 최종 점수 >= 6.0 THEN 등급은 'C', 권고는 '유지.'
ELSE IF 최종 점수 >= 5.0 THEN 등급은 'D', 권고는 '부분매도 or 유지.'
ELSE IF 최종 점수 >= 4.0 THEN 등급은 'E', 권고는 '부분매도.'
ELSE (최종 점수 < 4.0) THEN 등급은 'F', 권고는 '전량매도.'
"""
            st.code(final_rules, language='text')

if __name__ == "__main__":
    main()