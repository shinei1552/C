from selenium import webdriver
from selenium.webdriver.common.keys import Keys
from selenium.webdriver.common.by import By
from selenium.webdriver.support.ui import WebDriverWait
from selenium.webdriver.support import expected_conditions as EC

# ブラウザを開く。
driver = webdriver.Chrome(executable_path='ウェブドライバを設置したフルパス')

# Googleの検索TOP画面を開く。
driver.get("ログインページのURLを入力")

# ログインボタンが表示されるまで待機
wait = WebDriverWait(driver, 10)  # 最大10秒待機
login_btn = wait.until(EC.element_to_be_clickable((By.XPATH, '//*[@id="Login"]/div/p[1]/a')))
login_btn.click()

# ログインID入力フィールドが表示されるまで待機
login_id = wait.until(EC.presence_of_element_located((By.NAME, "login")))
login_id.send_keys("ログインIDを入力")

# 次へボタンがクリック可能になるまで待機
next_btn = wait.until(EC.element_to_be_clickable((By.NAME, "btnNext")))
next_btn.click()

# パスワード入力フィールドが表示されるまで待機
password = wait.until(EC.presence_of_element_located((By.NAME, "passwd")))
password.send_keys("パスワードを入力")

# ログインボタンがクリック可能になるまで待機
login_btn = wait.until(EC.element_to_be_clickable((By.NAME, "btnSubmit")))
login_btn.click()

# 必要な処理が終わったら、ブラウザを終了する。
driver.quit()
