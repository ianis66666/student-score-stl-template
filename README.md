# C++ Template 延伸自主練習作業

主題：STL 與基礎資料結構入門  
第 2 週整合應用小專題：學生成績管理系統

## GitHub Repository

> 請將以下網址改成實際的 Public GitHub repository 網址後再繳交：

https://github.com/your-account/student-score-stl-template

## 專案說明

本專案使用 C++17 撰寫一個簡單的學生成績管理系統，整合 Chapter 16 Templates 的 function template 觀念與 STL containers / algorithms。

程式包含以下功能：

1. 新增學生資料
2. 列出所有學生
3. 依成績由高到低排序
4. 依學號查詢學生
5. 統計平均分數、最高分、最低分、及格人數、不及格人數

## 使用到的 C++ / STL 內容

- `struct Student`：儲存學生資料
- `vector<Student>`：儲存學生清單
- `map<string, size_t>`：以學號建立索引，協助快速查詢
- `sort()`：依成績由高到低排序
- `template function`：`getMax` 與 `getMin` 用於統計最高分與最低分
- lambda expression：作為 `sort()` 的比較規則

## 檔案結構

```text
student-score-stl-template/
├── main.cpp
├── README.md
└── report.md
```

## 編譯方式

請使用支援 C++17 的 g++ 編譯：

```bash
g++ -std=c++17 main.cpp -o main
```

## 執行方式

Windows PowerShell：

```powershell
.\main.exe
```

macOS / Linux：

```bash
./main
```

## 操作選單

```text
1. Add student
2. List all students
3. Sort by score
4. Search by id
5. Show statistics
0. Exit
```

## 範例操作

輸入：

```text
1
S001
Alice
88
1
S002
Bob
59
1
S003
Cindy
96
2
3
2
4
S001
5
0
```

可能輸出：

```text
Student added successfully.
Student added successfully.
Student added successfully.

ID          Name                   Score
----------------------------------------
S001        Alice                     88
S002        Bob                       59
S003        Cindy                     96

Students sorted by score from high to low.

ID          Name                   Score
----------------------------------------
S003        Cindy                     96
S001        Alice                     88
S002        Bob                       59

ID: S001
Name: Alice
Score: 88

Average score: 81.00
Highest score: 96
Lowest score: 59
Passed students: 2
Failed students: 1
```

## 重複學號處理方式

本程式採用「拒絕新增」策略。若輸入的學號已存在，程式會顯示：

```text
Student id already exists. Add failed.
```

這樣可以避免同一位學生資料被不小心覆蓋。
