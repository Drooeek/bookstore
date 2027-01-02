# 总体设计

| 项 | 内容 |
| --- | --- |
| **项目名称** | 书店管理系统（bookstore）|
| **文档作者** | 朱逸可 |
| **开发环境** | C++ |

## 1 程序功能概述

本项目为 C++17 实现的书店管理系统，提供命令行（CLI）和 Qt 6 图形界面（GUI）两种交互入口，面向游客、顾客、销售人员、店长四类角色，包含账户管理、图书管理、日志报表三大业务模块，支持分级权限控制与嵌套登录；

主体业务记录及索引存储于外存，按需读写；登录栈、临时命令和界面状态保存在内存中。

CLI 支持指令输入直至 EOF / `quit` / `exit`，非法指令统一输出 `Invalid`。GUI 通过按钮和输入对话框收集参数，正常结果显示在只读文本区域，错误通过对话框提示。

指令及其所需的最低用户权限如下：

| 用户角色 | 权限值 | 可执行指令 | 指令说明 | 指令格式 |
| --- | --- | --- | --- | --- |
| 游客 | 0 | `quit` | 退出系统 | `quit` |
|  |  | `exit` | 退出系统 | `exit` |
|  |  | `register` | 注册新账户，权限为顾客 | `register [UserID] [Password] [Username]` |
|  |  | `su` | 登录到指定的已有用户 | `su [UserID] ([Password])?` |
| 顾客 | 1 | `logout` | 退出登录栈顶的用户 | `logout` |
|  |  | `show` | 根据需求查询图书 | `show (-ISBN=[ISBN] \| -name="[BookName]" \| -author="[Author]" \| -keyword="[Keyword]")?` |
|  |  | `buy` | 购买指定数量的指定图书 | `buy [ISBN] [Quantity]` |
|  |  | `passwd` | 修改用户的登录密码（只有店长无需输入原密码） | `passwd [UserID] ([CurrentPassword])? [NewPassword]` |
| 销售人员 | 3 | `select` | 选中一本图书进行后续操作 | `select [ISBN]` |
|  |  | `modify` | 修改当前选中图书的信息 | `modify (-ISBN=[ISBN] \| -name="[BookName]" \| -author="[Author]" \| -keyword="[Keyword]" \| -price=[Price])+` |
|  |  | `import` | 图书进货 | `import [Quantity] [TotalCost]` |
|  |  | `useradd` | 创建新用户，并指定目标权限 | `useradd [UserID] [Password] [Privilege] [Username]` |
| 店长 | 7 | `delete` | 删除指定用户 | `delete [UserID]` |
|  |  | `show finance` | 查看财务汇总 | `show finance ([Count])?` |
|  |  | `log` | 输出全部操作日志 | `log` |
|  |  | `report finance` | 生成财务报表 | `report finance` |
|  |  | `report employee` | 生成员工工作报告 | `report employee` |

## 2 主体逻辑说明

### 2.1 总体架构

```mermaid
flowchart TD
    CLI["CLI: src/main.cpp"] --> P["Parser"]
    GUI["GUI: Window"] --> B["Backend"]
    B --> P
    P --> C["Commands"]
    C --> M["Manager"]
    M --> R["RecordArray"]
    M --> U["UnrolledMap"]
    R --> D["data/"]
    U --> D
```

CLI 和 GUI 共同链接静态库 `bookstore_core`，复用命令解析、权限校验、业务执行及持久化逻辑。GUI 不直接操作数据文件。

### 2.2 CLI 执行链路

1. 主程序读取输入行，进行分词及基础预处理。
2. 根据命令类型调用相应 Parser，校验语法并构造命令对象。
3. Commands 校验权限及业务条件，调用 Manager 完成读写。
4. 正常结果按规定输出，非法操作由入口层捕获异常并输出 `Invalid`。

### 2.3 GUI 执行链路

1. `Window::command()` 绑定按钮与命令参数，使用 `QInputDialog` 逐项收集输入；取消时不执行命令。
2. `Backend::run()` 将 Qt 字符串转换为 UTF-8 命令参数，拒绝控制字符，分发至原有 Parser 和 Commands。
3. `Capture` 临时接管标准输出缓冲区，并在析构时恢复；后端输出转换为 `QString` 返回。
4. `Window::execute()` 捕获业务异常，登录或注销成功时重建页面。
5. `showResult()` 展示完整返回文本，不设置日志白名单；空字符串显示操作成功。

### 2.4 会话与权限

登录栈由后端维护，栈顶账户决定当前权限。每个登录帧独立保存选书状态，ISBN 修改时通过 `renameSelected()` 更新相关会话。GUI 根据权限决定按钮是否显示，最终权限校验仍由 Commands 负责。

## 3 代码文件结构

```
Bookstore-2025/
├── include/
│   ├── parser/
│   │   ├── UserParser.hpp
│   │   ├── BookParser.hpp
│   │   └── LogParser.hpp
│   ├── commands/
│   │   ├── UserCommands.hpp
│   │   ├── BookCommands.hpp
│   │   └── LogCommands.hpp
│   ├── manager/
│   │   ├── UsersManager.hpp
│   │   ├── BooksManager.hpp
│   │   └── LogsManager.hpp
│   ├── utils/
│   │   ├── DataPath.hpp
│   │   ├── Error.hpp
│   │   ├── UnrolledMap.hpp
│   │   ├── RecordArray.hpp
│   │   ├── Utf8.hpp
│   │   └── Utils.hpp
│   ├── Key.hpp
│   └── Model.hpp
├── src/
│   ├── parser/
│   │   ├── UserParser.cpp
│   │   ├── BookParser.cpp
│   │   └── LogParser.cpp
│   ├── commands/
│   │   ├── UserCommands.cpp
│   │   ├── BookCommands.cpp
│   │   └── LogCommands.cpp
│   ├── manager/
│   │   ├── UsersManager.cpp
│   │   ├── BooksManager.cpp
│   │   └── LogsManager.cpp
│   └── main.cpp
├── data/
├── gui/
│   ├── include/Backend.hpp
│   ├── include/Window.hpp
│   ├── src/Backend.cpp
│   ├── src/Window.cpp
│   ├── src/main.cpp
│   └── CMakeLists.txt
├── tests/
├── docs/
├── CMakeLists.txt
├── .clang-format.txt
├── .gitignore
└── README.md
```

## 4 功能设计

### 模块功能概述

1. **UserParser**   

负责用户相关指令：`su`、`logout`、`register`、`passwd`、`useradd`、`delete`。

- 解析参数；

- 校验 UserID、密码、用户名、权限的字符集、长度限制；

- 识别格式错误；

- 输出结构化用户命令信息。

2. **BookParser**   

负责图书相关指令：`show`、`buy`、`select`、`modify`、`import`。

- 解析参数；

- 校验 ISBN、书名、作者、关键词、数量、价格格式；

- 检查关键词分段合法性；

- 输出结构化图书命令信息。

3. **LogParser**   

负责日志报表指令：`show finance`、`log`、`report finance`、`report employee`。

- 识别报表关键词；

- 解析可选 Count 参数；

- 校验数字范围与格式；

- 输出结构化日志命令信息。

4. **UserCommands**   

用户业务逻辑层：

- 维护登录栈、注册、登录校验、改密码、新增/删除用户；

- 权限校验；

- 写入操作日志。

5. **BookCommands**   

图书业务逻辑层：

- 图书查询、购买、选中、修改信息、进货；

- 库存、金额校验；

- 生成财务流水。

6. **LogCommands**   

日志业务逻辑层：

- 财务统计、财务报表、员工工作报告、日志输出；

- 格式化报表输出。

7. **UsersManager**   

用户持久化层：

- 账户文件初始化；

- 按 UserID 增、删、改、查；

- 程序首次运行自动创建 root 店主账户。

8. **BooksManager**   

图书持久化层：

- 图书记录增、删、改、查；

- 支持按 ISBN 有序遍历。

9. **LogsManager**   

日志持久化层：

- 追加财务、操作记录；

- 支持顺序遍历日志、按记录下标统计最近 N 笔财务记录；员工报告通过工作记录索引分组输出。

10. **RecordArray**   

存储组件：外存定长数组模板；

- 以追加为主，支持按下标读取、修改。

11. **UnrolledMap**   

存储组件：外存映射容器模板，底层是分块链表；

- 按主键有序组织；

- 支持查找、插入、删除、顺序遍历。

12. **Utils**   

通用工具：

- 字符串处理；

- 字符合法校验；

- 数字与浮点数格式化转换；

13. **Window**

负责界面构建、语言切换、参数输入、命令触发及结果展示。通过权限判断显示对应操作按钮，默认英文。

14. **Backend**

持有三个 Manager 和 LoginStack，负责参数转换、命令分发及购买金额、进货库存的溢出预检查。

15. **Capture**

采用 RAII 管理标准输出缓冲区的临时替换与恢复，禁止复制，避免异常导致输出缓冲区未恢复。

### 功能结构图

![error](./figures/bookstore_function.png)

## 5 数据库设计



| 文件名 | 用途 | 底层组件 | Key->Value |
| --- | --- | --- | --- |
| `users.dat` | 全部账户信息 | `RecordArray<Account>` | 无 |
| `users.idx` | 账户 UserID 索引 | `UnrolledMap<UserID, long long>` | `[userid]`->`index` |
| `book.dat` | 全部图书信息 | `RecordArray<Book>` | 无 |
| `isbn.idx` | 图书 ISBN 索引 | `UnrolledMap<ISBN, long long>` | `[ISBN]`->`index` |
| `name.idx` | 图书书名索引 | `UnrolledMap` | 书名 → 记录下标（ISBN 用于排序） |
| `author.idx` | 图书作者索引 | `UnrolledMap` | 作者 → 记录下标（ISBN 用于排序） |
| `keyword.idx` | 图书关键词索引 | `UnrolledMap` | 关键词 → 记录下标（ISBN 用于排序） |
| `finance.dat` | 财务流水记录 | `RecordArray<FinanceRecord>` | 无 |
| `operation.dat` | 操作日志记录 | `RecordArray<OperationRecord>` | 无 |
| `operation.idx` | 操作 UserID 索引 | `UnrolledMap<UserID, long long>` | `[userid]`->`index` |



### （1）

文件后缀类型代表了该文件的存储方式：

| 后缀 | 名称 | 底层组件 | 用途与读写 |
| --- | --- | --- | --- |
| `.dat` | 数据文件 | `RecordArray<T>` | 存放完整业务结构体；支持按偏移随机读取、原地覆盖更新、追加写入；记录分配后偏移固定 |
| `.idx` | 索引文件 | `UnrolledMap<Key, Value>` | 外存有序块状链表，保存键值映射；按索引升序维护数据；支持插入、删除、修改、单点 / 范围查找 |

### （2）

数据文件单条记录格式如下：

### users.dat 单条记录

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| userid | `char[31]` | 用户 ID，`'\0'` 结尾，最大 30 字符，全局唯一 |
| username | `char[31]` | 显示名称，`'\0'` 结尾，最大 30 字符 |
| password | `char[31]` | 密码，`'\0'` 结尾，最大 30 字符 |
| privilege | `int` | 权限，包括 `{0} {1} {3} {7}` |

### book.dat 单条记录

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| isbn | `char[21]` | ISBN，`'\0'` 结尾，最大 20 字符，全局唯一 |
| bookname | `char[241]` | 书名，`'\0'` 结尾，容量 240 字节（不含结尾空字符，合法字符数由 Parser 校验） |
| author | `char[241]` | 作者，`'\0'` 结尾，容量 240 字节（不含结尾空字符，合法字符数由 Parser 校验） |
| keyword | `char[241]` | 关键词，`'\|'` 分隔，`'\0'` 结尾，容量 240 字节（不含结尾空字符，合法字符数由 Parser 校验） |
| stock | `long long` | 库存数量 |
| price | `long long` | 单价 |

### finance.dat 单条流水

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| is_income | `bool` | `true` = 销售收入，`false` = 进货支出 |
| isbn | `char[21]` | 关联图书 `ISBN` |
| quantity | `long long` | 交易数量 |
| amount | `long long` | 交易金额 |

### operation.dat 单条操作日志

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| userid | `char[31]` | 操作用户 |
| operation | `char[11]` | 操作名称字符串 |
| is_work | `bool` | 是否属于员工工作记录 |
| detail | `char[1024]` | 操作详情文本 |

## 6 类、结构体设计

下面列举主要结构体、类及接口。未逐项核验的历史接口摘录仅供设计参考，完整签名以仓库头文件为准。

### 基础数据

```cpp
// ========== Account ==========
struct Account {
    char userid[31]    = {};
    char username[31]  = {};
    char password[31]  = {};
    int privilege      = 0;
};
// ========== Book ==========
struct Book {
    char isbn[21]     = {};
    char bookname[241] = {};
    char author[241]   = {};
    char keyword[241]  = {};
    long long price   = 0;
    long long stock   = 0;
};
```

### 日志

```cpp
// ========== Record ==========
struct FinanceRecord {
    bool is_income     = false;
    long long amount   = 0;
    char isbn[21]      = {};
    long long quantity = 0;
};
struct OperationRecord {
    char operation[11] = {};
    char userid[31]    = {};
    bool is_work       = false;
    char detail[1024]   = {};
};
```

### 登录栈

```cpp
// ========== LoginFrame ==========
struct LoginFrame {
    char userid[31]        = {".visitor"};
    int privilege          = 0;
    char selected_isbn[21] = {};
    bool has_selected      = false;
};
class LoginStack {
public:
    void push(const LoginFrame& frame);
    void pop();
    const LoginFrame& top() const;
    bool empty() const;
    bool isLoggedIn(const char* userid) const;
    void renameSelected(const char* old_isbn, const char* new_isbn);
};
```



### 键值

```cpp
// ========== Key/Value ==========
struct UserID {
    char userid[31] = {};
    bool operator<(const UserID &o) const {
        return strcmp(userid, o.userid) < 0;
    }
    bool operator==(const UserID &o) const {
        return strcmp(userid, o.userid) == 0;
    }
};
struct ISBN {
    char isbn[21] = {};
    bool operator<(const ISBN &o) const {
        return strcmp(isbn, o.isbn) < 0;
    }
    bool operator==(const ISBN &o) const {
        return strcmp(isbn, o.isbn) == 0;
    }
};
struct BookName {
    char bookname[241] = {};
    bool operator<(const BookName &o) const {
        return strcmp(bookname, o.bookname) < 0;
    }
    bool operator==(const BookName &o) const {
        return strcmp(bookname, o.bookname) == 0;
    }
};
struct Author {
    char author[241] = {};
    bool operator<(const Author &o) const {
        return strcmp(author, o.author) < 0;
    }
    bool operator==(const Author &o) const {
        return strcmp(author, o.author) == 0;
    }
};
struct Keyword {
    char keyword[241] = {};
    bool operator<(const Keyword &o) const {
        return strcmp(keyword, o.keyword) < 0;
    }
    bool operator==(const Keyword &o) const {
        return strcmp(keyword, o.keyword) == 0;
    }
};
```

### 指令层

```cpp
// ========== UserCommand ==========
enum class UserCommandType : int {
    kSu,
    kLogout,
    kRegister,
    kPasswd,
    kUseradd,
    kDelete
};
namespace UserMask {
    constexpr unsigned int kPassword = 1u << 0;
}
struct UserCommand {
    UserCommandType type   = UserCommandType::kSu;
    unsigned int mask      = 0;
    char userid[31]        = {};
    char password[31]      = {};
    char new_password[31]  = {};
    char username[31]      = {};
    int privilege          = 0;
};
class UserCommands {
public:
    static void execute(const UserCommand &command,
                 LoginStack &login_stack,
                 UsersManager &users_manager,
                 LogsManager &logs_manager);
};
// ========== BookCommand ==========
enum class BookCommandType {
    kShow,
    kBuy,
    kSelect,
    kModify,
    kImport,
    kClear
};
namespace BookMask {
    constexpr unsigned int kISBN     = 1u << 0;
    constexpr unsigned int kName     = 1u << 1;
    constexpr unsigned int kAuthor   = 1u << 2;
    constexpr unsigned int kKeyword  = 1u << 3;
    constexpr unsigned int kQuantity = 1u << 4;
    constexpr unsigned int kPrice   = 1u << 5;
};
struct BookCommand {
    BookCommandType type  = BookCommandType::kShow;
    unsigned int mask    = 0;
    char isbn[21]        = {};
    char name[241]        = {};
    char author[241]      = {};
    char keyword[241]     = {};
    long long quantity   = 0;
    long long price      = 0;
    long long total_cost = 0;
};
class BookCommands {
public:
    static void execute(const BookCommand &command,
                        LoginStack &login_stack,
                        BooksManager &books_manager,
                        LogsManager &logs_manager);
};
// ========== LogCommand ==========
enum class LogCommandType : int {
    kShowFinance,
    kLog,
    kReportFinance,
    kReportEmployee
};
namespace LogMask {
    const unsigned int COUNT = 1u << 0;
}
struct LogCommand {
    LogCommandType type  = LogCommandType::kShowFinance;
    unsigned int mask    = 0;
    long long count      = 0;
};
class LogCommands {
public:
    static void execute(const LogCommand &command,
                        LoginStack &login_stack,
                        LogsManager &logs_manager);
};
```

### 解析层

```cpp
// ========== UserParser ==========
class UserParser {
public:
    static void parse(const std::vector<std::string> &tokens, UserCommand &out);
};
// ========== BookParser ==========
class BookParser {
public:
    static void parse(const std::vector<std::string> &tokens, BookCommand &command);
};
// ========== LogParser ==========
class LogParser {
public:
    static void parse(const std::vector<std::string> &tokens, LogCommand &command);
};
```

### 管理层

```cpp
// ========== UsersManager ==========
class UsersManager {
public:
    bool findByUserID(const char *userid, Account &out) const;
    bool addUser(const Account &account);
    bool updateUser(const Account &account);
    bool removeUser(const char *userid);
    void clear();
};
// ========== BooksManager ==========
class BooksManager {
public:
    bool findByISBN(const char* isbn, Book &out) const;
    void selectBook(const char *isbn);
    bool modifyBook(const char *isbn, const Book& new_book);
    bool importBook(const char *isbn, long long quantity);
    bool buyBook(const char *isbn, long long quantity);
    void showByISBN(const char *isbn) const;
    void showByBookName(const char *name) const;
    void showByAuthor(const char *author) const;
    void showByKeyword(const char *keyword) const;
    void showAllBook() const;
    void clear();
};
// ========== LogsManager ==========
class LogsManager {
public:
    void appendFinance(const FinanceRecord &record);
    void appendOperation(const OperationRecord &record);
    bool showLastFinance(long long count) const;
    void showAllFinance() const;
    void reportOperation() const;
    void reportFinance() const;
    void reportEmployee() const;
    void clear();
};
```

### 存储组件

```cpp
// ========== RecordArray ==========
template<class T, long long info_len = 2>
class RecordArray {
public:
    explicit RecordArray(const std::string& filename);
    long long append(const T& t);
    bool update(const long long index, const T& t);
    bool get(const long long index, T& t) const;
    void erase(long long block_index);
    void clear();
    long long size() const;
}
// ========== UnrolledMap ==========
template<class Key, class Value>
class UnrolledMap {
public:
    explicit UnrolledMap(const std::string& filename);
    bool insert(const Key& key, const Value& value);
    bool erase(const Key& key, const Value& value);
    bool find(const Key& key, std::vector<Value> &out) const;
    template<class Func>
    bool forEachValue(Func callback) const;
    template<class Func>
    bool forEachEntry(Func callback) const;
    void clear();
}
```

### 辅助类

```cpp
#pragma once
#include <string>
#include <cstring>
#include <vector>
class Utils {
public:
    static bool isValidUserId(const std::string &s);
    static bool isValidPassword(const std::string &s);
    static bool isValidUsername(const std::string &s);
    static bool isValidPrivilege(const std::string &s);
    static bool isValidISBN(const std::string &s);
    static bool isValidBookName(const std::string &s);
    static bool isValidAuthor(const std::string &s);
    static bool isValidKeyword(const std::string &s);
    static bool isValidSingleKeyword(const std::string &s);
    template<class Func>
    static void forEachKeyword(const char *s, Func callback);
    static bool validQuantity(const std::string &s, long long &out);
    static bool validCount(const std::string &s, long long &out);
    static bool validMoney(const std::string &s, long long &out);
    static std::string amountToString(long long amount);
    static std::vector<std::string> split(std::string &line);
}
```

### 错误类

```cpp
class Error : public std::runtime_error {
public:
    explicit Error(std::string&& message);
    const std::string& message() const noexcept;
}
```
### GUI 类与接口

`bookstore_gui` 命名空间内包含以下类型：

| 类型 | 主要接口或成员 | 职责 |
| --- | --- | --- |
| Field | label、secret | 输入项名称及密码隐藏标志 |
| Window | Window() | 主窗口构造 |
| Window | text、rebuild、button、command、execute、showResult（私有） | 界面及交互控制 |
| Backend | privilege()、user()、selected()、run(const QStringList&) | 会话查询与命令执行 |
| Capture | Capture()、析构函数、text() | 捕获并恢复标准输出 |

Window 继承 QMainWindow，持有 Backend、语言状态、操作布局及只读输出控件。界面重建不重新创建 Backend，因此保留登录状态。

## 7 构建与测试设计

### 7.1 构建目标

| 目标 | 类型 | 说明 |
| --- | --- | --- |
| bookstore_core | 静态库 | Parser、Commands、Manager |
| code | 可执行程序 | CLI |
| bookstore_gui | 可执行程序 | Qt 6 Widgets GUI |

根目录 CMake 配置 C++17、数据目录及核心库，通过 `add_subdirectory(gui)` 引入 GUI。`BUILD_BOOKSTORE_GUI` 控制 GUI 目标是否构建；当前根配置仍无条件查找 Qt6 Widgets。

### 7.2 测试设计

测试脚本读取 `testcases/config.json`，按组执行输入文件并比较标准答案，记录耗时、错误及组得分。同组测试点保留业务数据，不同组应隔离数据。

由于后端数据路径由 CMake 编译定义确定，仅改变子进程工作目录不能重定向数据。测试应使用独立构建及独立数据目录，或在关闭其他程序后备份实际 data/，测试完成再恢复。异常中断后的备份应保留以便人工恢复。

GUI 验收覆盖四级权限、嵌套登录、语言切换、账户操作、图书操作、财务统计及完整日志展示。

