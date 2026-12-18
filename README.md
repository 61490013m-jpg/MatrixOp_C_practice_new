# MatrixOp_C 矩陣運算練習

C 語言矩陣運算練習專案。本文件同時是**給完全沒用過 Git / GitHub 的組員的新手指南**，
請每位組員在寫任何程式碼之前，**務必先完整讀過一遍**。

---

## ⚠️ 最重要的一條規則（先看這段！）

### 永遠、永遠不要在 `main` 分支上直接修改或提交程式碼！

- `main` 是「主線」，必須保持乾淨、隨時可用。
- 所有新功能、新程式碼，都要先在**自己的分支（branch）**上開發。
- 正確流程：**切分支 → 在分支上寫程式 → commit → push 自己的分支 → 開 Pull Request 合併回 main**。

為什麼？

- 如果大家都在 main 上直接改，很容易互相**蓋掉**程式碼。
- 一旦 main 被改壞或產生衝突，會**影響所有人**，也很難還原。
- 分支（branch）就是讓三個人「平行開發、互不干擾」的安全機制。

**口訣：開發在分支，推送在分支，合併走 PR，main 保持乾淨。**

---

## 分支（Branch）分工表

| 分支名稱 | 任務 | 負責人 |
|---|---|---|
| `main` | 主線（**不直接修改**） | — |
| `feat/MatrixInverse3x3` | 3x3 矩陣聯立線性方程組 | （yo） |
| `feat/MatrixAddition` | 矩陣加法 | （yo） |
| `feat/MatrixTranspose` | 矩陣轉置 | （sam） |
| `feat/ElementwiseMultiplication` | 矩陣元素相乘（逐元素相乘） | （sam） |
| `feat/MatrixMultiplication` | 矩陣乘法 | （sam） |

**每位組員領一個分支，各做各的，不要搶別人在做的功能。**
確定負責人後，請把表格補完整。

---

## Branch 流程圖（老師指定）

![Branch 流程圖](docs/branches_demo.png)

圖怎麼看：

- **中間那條水平粗線是 `main`**；上、下每一列就是一個分支，從 `main` 切出去、做完再合併回 `main`。
- **最上面一條鏈**：`Det(2x2)` → `Det(3x3)` → `Adj(3x3)` → `Inv(3x3)` 前後相依，
  在同一個 `feat/MatrixInverse3x3` 分支上依序完成（4 個 commit），整條做完再合併回 `main`。
- **Addition / Transpose / Elementwise Mult / Matrix Mult**：各自是**獨立分支**，
  各自完成、各自合併回 `main`，互不干擾。
- **PInv(3x3)**：依賴 `Inv(3x3)` 的成果，要等 `Inv(3x3)` 合併回 `main` 之後才開工
  （所以目前**還不建立**這個分支，之後再建）。

---

## 給組員的協作小提醒

### 整條線共用一個分支：Det(2x2) → Inv(3x3)

Det(2x2) 到 Inv(3x3) 這條任務線**前後相依**（後面的步驟要用前面算出的結果），
所以**不需要拆成四個 branch**：

- 負責的組員在同一個 `feat/MatrixInverse3x3` 分支上，**依序完成 4 個 commit**；
- 全部完成後，再發 Pull Request 合併回 `main` 即可。

> 小提醒：在同一個分支上，也請把每次提交切成小步驟
> （例如先完成 Det(2x2) 提交一次，再往 Inv(3x3) 推進），
> 這樣老師和組員-review 時才看得懂每一步做了什麼，也比較容易rollback。

---

## 新手教學：從零開始

### 第 0 步：安裝 Git 並設定身分

- **macOS**：打開「終端機」（Terminal），輸入 `git --version`，通常已經有。
- **Windows**：到 <https://git-scm.com> 下載安裝。

安裝後設定你的名字和 email（讓 commit 記錄知道是誰寫的）：

```bash
git config --global user.name "你的[name]"
git config --global user.email "your@email.com"
```

### 第 1 步：下載（Clone）專案

```bash
git clone https://github.com/61490013m-jpg/MatrixOp_C_practice_new.git
cd MatrixOp_C_practice_new
```

### 第 2 步：查看所有分支，並切換到「你的」分支

```bash
git branch -a                      # 列出所有本地 + 遠端分支
git switch feat/MatrixAddition     # 切換到你的分支（以矩陣加法為例）
```

> 舊版 Git 沒有 `switch` 的話，用 `git checkout feat/MatrixAddition` 效果相同。

**切換分支後，請用 `git branch` 再確認一次目前所在分支，確定不是 `main` 才開始改檔案。**

### 第 3 步：開始工作前，先同步 main 的最新進度（建議每次都做）

```bash
git pull origin main
```

這會把 main 的最新程式碼合併進你的分支，避免之後累積太多差異、產生大衝突。

### 第 4 步：寫程式 → 提交（commit，存一個「存檔點」）

```bash
git status                        # 查看目前改了哪些檔案
git add matrixOp.c                # 把改動的檔案加入暫存區（全部檔案可用 git add .）
git commit -m "完成矩陣加法函式"    # 提交！引號中要寫清楚這次做了什麼
```

> 小提醒：commit 訊息要具體，例如「新增 transpose 函式」「修復乘法迴圈邊界錯誤」，
> 不要只寫「改一下」「update」，之後大家會看不出每次提交做了什麼。

### 第 5 步：推送（push）到遠端「你自己的分支」

```bash
git push -u origin feat/MatrixAddition
```

> 這個分支之後這輩子**只 push 到這個分支**，絕不要 push 到 main。
> （第一次 push 用上面完整指令並加 `-u`，之後就可以簡化成 `git push`。）

### 第 6 步：開 Pull Request（PR），合併回 main

1. 到 GitHub 上的專案頁面。
2. 點上方 **「Pull request」** → **「New pull request」**。
3. 確認方向：`base: main` ← `compare: 你的分支`（例如 `feat/MatrixAddition`）。
4. 確認改動的內容都正確後 → **Create pull request** → 請組員或負責人審核 → **Merge**。

---

## 日常工作流程（背起來）

```bash
git switch 你的分支       # 1. 確認自己在自己的分支上（git branch 確認）
git pull origin main     # 2. 同步 main 最新內容
# ... 寫程式 ...
git add .                # 3. 加入更動的檔案
git commit -m "說明"     # 4. 提交
git push                 # 5. 推送到自己的遠端分支
```

---

## 常用指令小抄

| 指令 | 用途 |
|---|---|
| `git status` | 看目前改了什麼、在哪個分支 |
| `git branch -a` | 看所有本地與遠端分支 |
| `git switch 分支名` | 切換分支 |
| `git switch -c 新分支名` | 建立新分支並切換過去 |
| `git add 檔案` | 把改動加入暫存區 |
| `git commit -m "訊息"` | 提交（存檔點） |
| `git push` | 推送到遠端 |
| `git pull` | 抓取遠端最新版本並合併 |
| `git log --oneline` | 查看提交歷史 |
| `git diff` | 看尚未提交的更動內容 |

---

## 新手常見問題（FAQ）

### Q1：我不小心在 main 上改了檔案、甚至commit了，怎麼辦？

**先不要慌，更不要直接 `git push origin main`！**

- **還沒 push 到遠端**：

  ```bash
  git branch 我的分支              # 先把目前狀態存到新分支（確保更動不會遺失）
  git switch main
  git reset --soft HEAD~1          # 撤銷剛才的 commit（程式碼改動會保留）
  git switch 我的分支
  git commit -m "正確的提交"       # 在正確分支上重新提交
  ```

- **已經 push 到遠端 main**：馬上告知Repo負責人，**不要**自行用 `git push --force` 強制覆蓋。

### Q2：push 時被拒絕（rejected / non-fast-forward）？

代表遠端的分支比你本地的新（可能組員先推了）。解法：

```bash
git pull origin 你的分支
# 若有衝突先解決（見 Q3），然後再 push
git push
```

### Q3：什麼是衝突（conflict）？怎麼解決？

當「同一個檔案的同一個地方」被兩個不同的人改成不一樣的內容時，Git 無法自動判斷，會產生衝突。
打開檔案會看到：

```text
<<<<<<< HEAD
你分支的內容
=======
對方分支的內容
>>>>>>> 某分支
```

處理方式：手動刪掉標記符號，保留**正確的內容**，然後：

```bash
git add 檔案
git commit -m "解決衝突"
git push
```

### Q4：哪些東西「不要」commit 進去？

- 編譯產物：`*.o`、執行檔
- 編輯器／工具的本地設定檔
- 暫存檔、ZIP 壓縮檔

### Q5：怎麼確認我的提交有沒有成功？

```bash
git log --oneline    # 看最近的提交記錄
git status           # 確認沒有未提交（未追蹤/未暫存）的檔案
```

---

## 一句話總結

> **開分支、在分支上寫、commit、push 到自己的分支、開 PR 合併回 main。
> main 神聖不可侵犯，誰都不准直接在 main 上commit。**
