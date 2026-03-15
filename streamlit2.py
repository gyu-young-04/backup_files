import streamlit as st
import requests
from bs4 import BeautifulSoup
import pandas as pd

st.title("네이버증권 기업 재무 & 주가 지표 조회")

# 1️⃣ 사용자 입력
corp_code = st.text_input("조회할 기업 코드 입력 (예: 삼성전자 005930):", "005930")

# 2️⃣ 조회 버튼
if st.button("조회"):

    # -----------------
    # 2-1. 재무제표 페이지
    # -----------------
    finance_url = f"https://finance.naver.com/item/main.nhn?code={corp_code}"
    headers = {"User-Agent": "Mozilla/5.0"}
    res = requests.get(finance_url, headers=headers)
    soup = BeautifulSoup(res.text, "html.parser")

    # 3️⃣ 연간 재무제표 가져오기
    try:
        finance_table = soup.find("table", {"class": "tb_type1 tb_num"})
        if finance_table is None:
            st.warning("재무 테이블을 찾을 수 없습니다.")
        else:
            # 테이블 헤더
            years = [th.get_text() for th in finance_table.find("tr").find_all("th")[1:3]]  # 최근 2년
            data_rows = finance_table.find_all("tr")[1:]  # 실제 데이터
            finance_data = {}
            for row in data_rows:
                cols = row.find_all("td")
                if len(cols) >= 2:
                    key = row.find("th").get_text()
                    values = [c.get_text().replace(",", "") for c in cols[:2]]
                    finance_data[key] = values

            df_finance = pd.DataFrame(finance_data, index=years).T
            st.subheader("연간 재무제표 (최근 2년)")
            st.dataframe(df_finance)
    except Exception as e:
        st.error(f"재무제표 조회 중 오류 발생: {e}")

    # -----------------
    # 2-2. 주가 지표 가져오기
    # -----------------
    try:
        # 주요 투자지표 테이블
        invest_table = soup.find("table", {"class": "per_table"})
        invest_data = {}
        if invest_table:
            for row in invest_table.find_all("tr"):
                th = row.find("th")
                td = row.find("td")
                if th and td:
                    key = th.get_text().strip()
                    value = td.get_text().strip()
                    invest_data[key] = value

            df_invest = pd.DataFrame(list(invest_data.items()), columns=["지표", "값"])
            st.subheader("주요 투자지표")
            st.dataframe(df_invest)
        else:
            st.warning("주요 투자지표 테이블을 찾을 수 없습니다.")
    except Exception as e:
        st.error(f"주가 지표 조회 중 오류 발생: {e}")