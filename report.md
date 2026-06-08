# C++ Template 延伸自主練習作業報告

## 封面

課程主題：Chapter 16 Templates 延伸自主練習  
作業主題：STL 與基礎資料結構入門  
正式繳交專題：學生成績管理系統  
使用語言：C++17  

GitHub Repository：

> 請將以下網址改成實際的 Public GitHub repository 網址後再繳交：

https://github.com/your-account/student-score-stl-template

---

## 第 1 頁：自主學習主題與目標

本次自主學習的主題是「STL 與基礎資料結構入門」。這個主題接續 Chapter 16 Templates 的內容，從 function template 與 class template 的基本觀念，延伸到 C++ 標準模板函式庫 STL。STL 是 Standard Template Library 的縮寫，裡面提供許多常用的容器、演算法與工具，例如 `vector`、`stack`、`queue`、`set`、`map` 與 `sort()`。這些工具本質上都與 template 有關，因為它們可以套用在不同的資料型別上。

本次作業的主要目標不是只記住 STL 的語法，而是理解不同容器適合解決什麼問題。例如，當資料需要按照順序儲存並且可以使用索引存取時，可以使用 `vector`；當需要先進先出的排隊行為時，可以使用 `queue`；當需要根據 key 查找資料時，可以使用 `map`。透過這些練習，可以更清楚地知道資料結構和程式問題之間的關係。

本報告的正式專題是「學生成績管理系統」。這個系統使用 `struct` 儲存學生資料，使用 `vector<Student>` 保存學生清單，使用 `map<string, size_t>` 建立學號查詢索引，並使用 `sort()` 完成成績排序。統計功能則使用 template function `getMax` 與 `getMin` 來計算最高分與最低分，符合本次 Template 延伸挑戰題的要求。

---

## 第 2 頁：Template 與 STL 的關係

Template 是 C++ 中很重要的泛型程式設計工具。一般函式通常只能處理特定型別，例如只處理 `int` 或只處理 `double`。如果使用 function template，就可以讓同一個函式邏輯套用到不同型別上。例如本專題中的 `getMax` 函式可以比較兩個相同型別的資料，不只可以用在 `int`，也可以用在其他支援 `>` 運算子的型別。

本專題使用的 template function 如下：

```cpp
template <class T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <class T>
T getMin(T a, T b) {
    return (a < b) ? a : b;
}
```

STL 也大量使用 template。以 `vector<int>` 為例，`vector` 本身是一個 class template，而 `int` 是實際套用的型別。如果寫成 `vector<Student>`，代表同一個 vector 容器可以改成儲存 `Student` 結構。這表示 STL 容器可以用相同的操作方式處理不同型別的資料。

在本次專題中，`vector<Student>` 可以儲存多筆學生資料，`map<string, size_t>` 可以把字串學號對應到學生在 vector 中的位置。這兩個容器雖然儲存內容不同，但都使用 template 的觀念建立，因此可以彈性地處理不同型別。

---

## 第 3 頁：常見 STL 容器用途整理

STL 容器可以依照資料存放方式與操作需求分成不同類型。以下是本次自主學習中整理的幾種常見容器。

`vector` 是動態陣列，適合儲存一串有順序的資料。它可以用索引快速讀取元素，也可以使用 `push_back()` 在尾端新增資料。本專題使用 `vector<Student>` 儲存所有學生資料，因為學生清單需要列印、排序與逐一統計。

`stack` 是堆疊，特色是 LIFO，也就是 Last In First Out。最後放進去的資料會最先取出。它常用在括號配對、遞迴模擬、回上一步等問題。例如判斷 `{[()]}` 是否為合法括號配對時，可以把左括號推入 stack，遇到右括號時再取出最上層元素比對。

`queue` 是佇列，特色是 FIFO，也就是 First In First Out。最早加入的資料會最先被取出。它適合模擬排隊、任務處理與廣度優先搜尋等問題。例如服務櫃台排隊時，先加入隊伍的人應該先被服務。

`priority_queue` 是優先佇列，取出的不是最早加入的資料，而是優先權最高的資料。它常用於需要快速取得最大值、最小值或最高優先級任務的情境。

`set` 用來儲存不重複資料，並且通常會自動排序。它適合用來判斷某個值是否出現過，或整理一組唯一元素。

`map` 可以用 key 對應 value。本專題使用 `map<string, size_t>`，其中 key 是學生學號，value 是該學生在 `vector<Student>` 中的位置。這樣查詢學號時，不需要從頭到尾掃描整個 vector。

---

## 第 4 頁：第 2 週小專題設計說明

本專題設計一個簡單的「學生成績管理系統」，讓使用者透過選單操作學生資料。每位學生至少包含學號、姓名與成績三個欄位，因此使用 `struct Student` 定義資料格式：

```cpp
struct Student {
    string id;
    string name;
    int score;
};
```

主要資料結構使用 `vector<Student>`，原因是學生資料需要按照目前順序列出，也需要使用 `sort()` 依成績重新排序。`vector` 和 `sort()` 搭配非常自然，因為 `sort()` 可以直接使用 `students.begin()` 與 `students.end()` 指定排序範圍。

此外，本專題也使用 `map<string, size_t>` 建立學號索引。雖然只用 vector 也能查詢學生，但每次查詢都要從第一筆資料開始比對，資料多時效率較差。使用 map 後，可以用學號快速找到學生在 vector 中的位置。

本系統包含五個基本功能：新增學生資料、列出所有學生、依成績排序、依學號查詢學生，以及統計成績。重複學號的處理方式採用「拒絕新增」，也就是如果使用者輸入已存在的學號，程式會顯示錯誤訊息並取消新增。這樣可以避免原本資料被意外覆蓋。

---

## 第 5 頁：主要程式架構與重要程式片段

本專題的主要程式架構包含數個函式，讓每個功能獨立處理。這樣做可以讓 `main()` 保持清楚，也比較容易維護。

主要函式如下：

```text
showMenu()          顯示操作選單
readInteger()       讀取整數並處理錯誤輸入
readScore()         讀取 0 到 100 的成績
rebuildIndex()      排序後重建學號索引
addStudent()        新增學生
listStudents()      列出所有學生
sortByScore()       依成績排序
searchById()        依學號查詢
showStatistics()    顯示統計結果
```

排序功能使用 STL algorithm `sort()`，並搭配 lambda expression 指定排序規則：

```cpp
sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.id < b.id;
});
```

這段程式會先依照成績由高到低排序。如果兩位學生分數相同，就依照學號由小到大排序，讓輸出結果更穩定。

因為排序後學生在 vector 中的位置會改變，所以排序完成後必須呼叫 `rebuildIndex()` 重新建立 map 索引：

```cpp
void rebuildIndex(const vector<Student>& students, map<string, size_t>& idIndex) {
    idIndex.clear();
    for (size_t i = 0; i < students.size(); ++i) {
        idIndex[students[i].id] = i;
    }
}
```

---

## 第 6 頁：Template Function 使用位置

本次固定挑戰題要求設計 `getMax` 與 `getMin` 兩個 template function，並至少使用其中一個協助完成最高分或最低分統計。本專題同時使用兩個函式，分別計算最高分與最低分。

統計功能中的相關程式碼如下：

```cpp
int highest = students[0].score;
int lowest = students[0].score;

for (const Student& student : students) {
    total += student.score;
    highest = getMax(highest, student.score);
    lowest = getMin(lowest, student.score);
}
```

這裡的 `highest`、`lowest` 與 `student.score` 都是 `int` 型別，因此編譯器會自動產生適用於 `int` 的 `getMax<int>` 與 `getMin<int>`。這正是 template 的用途：程式設計者寫一次邏輯，編譯器依照實際使用的型別產生對應版本。

在成績統計中使用 template function 也讓程式更符合本章的學習目標。雖然最高分與最低分也可以直接用 `if` 判斷完成，但是使用 `getMax` 與 `getMin` 可以清楚展示 template function 在實際小專題中的應用。

---

## 第 7 頁：執行畫面或輸出結果

以下是一組測試資料：

```text
S001 Alice 88
S002 Bob 59
S003 Cindy 96
```

新增三位學生後，列出所有學生的輸出如下：

```text
ID          Name                   Score
----------------------------------------
S001        Alice                     88
S002        Bob                       59
S003        Cindy                     96
```

執行依成績排序後，再次列出所有學生：

```text
ID          Name                   Score
----------------------------------------
S003        Cindy                     96
S001        Alice                     88
S002        Bob                       59
```

查詢學號 `S001` 的輸出如下：

```text
ID: S001
Name: Alice
Score: 88
```

顯示統計結果如下：

```text
Average score: 81.00
Highest score: 96
Lowest score: 59
Passed students: 2
Failed students: 1
```

從結果可以確認，排序功能可以正確將最高分排在最前面，查詢功能可以依學號找到學生，統計功能也正確計算平均、最高分、最低分、及格與不及格人數。

---

## 第 8 頁：GitHub Repo Link 與檔案結構說明

正式繳交時，GitHub repository 必須設定為 Public，並且需要在 Ecourse 繳交欄位貼上完整網址。本報告封面也需要寫出同一個 repo link。

本專案建議的 GitHub repository 網址如下，實際繳交前請改成自己的 GitHub 帳號與 repository 名稱：

```text
https://github.com/your-account/student-score-stl-template
```

專案根目錄包含三個主要檔案：

```text
main.cpp
README.md
report.md
```

`main.cpp` 是正式小專題程式碼，包含學生成績管理系統的所有功能。`README.md` 說明專案用途、編譯方式、執行方式與範例輸出。`report.md` 是本次學習報告，說明自主學習目標、Template 與 STL 的關係、容器用途、專題設計、程式片段與心得。

編譯指令如下：

```bash
g++ -std=c++17 main.cpp -o main
```

執行指令如下：

```bash
./main
```

如果在 Windows PowerShell 中執行，檔名可能是：

```powershell
.\main.exe
```

---

## 第 9 頁：遇到的問題與解決方式

第一個遇到的問題是如何處理重複學號。如果使用者輸入相同學號，程式可以選擇覆蓋、拒絕新增或提示錯誤。本專題最後選擇拒絕新增，因為這樣比較能保護既有資料，也能避免使用者不小心輸入錯誤造成資料被覆蓋。

第二個問題是排序後 map 索引可能失效。因為 `map<string, size_t>` 儲存的是學生在 vector 中的位置，而 `sort()` 會改變 vector 中元素的位置。如果排序後不更新 map，查詢時就可能找到錯誤的學生。解決方式是在排序完成後呼叫 `rebuildIndex()`，重新把每個學生的學號對應到新的位置。

第三個問題是使用者可能輸入非整數成績。如果直接使用 `cin >> score`，遇到錯誤輸入時可能造成程式持續失敗。因此本專題使用 `readInteger()` 處理輸入錯誤，當使用者輸入非整數時會清除錯誤狀態並要求重新輸入。

第四個問題是統計功能必須處理沒有學生資料的情況。如果 vector 是空的，直接讀取 `students[0]` 會造成錯誤。因此 `showStatistics()` 一開始會先判斷 `students.empty()`，若沒有資料就輸出提示訊息並結束函式。

---

## 第 10 頁：學習心得與未來可延伸方向

透過本次作業，我更了解 template 與 STL 的關係。原本 template 可能只被看成函式可以支援不同型別的語法，但在使用 STL 後可以發現，C++ 標準函式庫中的許多常用工具其實都是 template 的實際應用。例如 `vector<int>`、`vector<Student>`、`map<string, int>` 和 `map<string, size_t>` 都是同一種容器模板套用不同型別後的結果。

這次專題也讓我練習如何依照需求選擇資料結構。學生資料需要保存順序、列出與排序，所以使用 `vector<Student>` 很適合；查詢學號時需要快速找到資料，所以另外使用 `map<string, size_t>` 建立索引。這比只使用單一容器更接近實際程式設計時的思考方式。

未來如果要延伸這個系統，可以加入刪除學生、修改成績、依姓名查詢、資料存檔與讀檔等功能。若加入檔案功能，就可以使用 `fstream` 將學生資料存成文字檔或 CSV 檔。若資料量更大，也可以比較 `vector` 線性搜尋與 `map` 查詢之間的效率差異。

此外，也可以加入更多 STL 容器。例如使用 `set<string>` 紀錄已出現過的姓名，使用 `priority_queue<Student>` 快速取得最高分學生，或使用 `queue<string>` 模擬補考排隊名單。這些延伸功能可以讓資料結構的用途更具體，也能為之後學習大二資料結構課程建立更好的基礎。
