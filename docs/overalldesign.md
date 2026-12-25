# 总体设计

| 项 | 内容 |
| --- | --- |
| **项目名称** | 书店管理系统（bookstore）|
| **文档作者** | 朱逸可 |
| **开发环境** | C++ |

## 1 程序功能概述

本项目为 C++ 实现的命令行书店管理系统，面向游客、顾客、销售人员、店长四类角色，包含账户管理、图书管理、日志报表三大业务模块，支持分级权限控制与嵌套登录；

所有主体数据实时读写外存，不常驻内存;

系统支持指令输入直至 EOF / `quit` / `exit`；异常错误统一输出 `Invalid`。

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

执行链路：

1. main.cpp 主程序：
    - 循环读取一行输入；
    - 对输入做基础预处理；
    - 分发给对应 Parser（UserParser / BookParser / LogParser）；
2. Parser 层接收到命令：
    - 解析语法；
    - 校验参数格式；
    - 输出结构化命令信息，解析失败输出 `Invalid`；
    - 解析成功得到结构化命令对象，交给对应的 Commands；
3. Commands 层接收到结构化命令：
    - 做权限校验，权限不足输出 `Invalid`；
    - 通过权限校验后执行业务逻辑；
    - 调用 UsersManager / BooksManager / LogManager 完成外存读写；
    - 按规范输出结果，异常输出 `Invalid`。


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
│   │   ├── Error.hpp
│   │   ├── UnrolledMap.hpp
│   │   ├── RecordArray.hpp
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
│   ├── main.cpp
│   └── server.cpp
├── data/
├── frontend/
├── tests/
├── docs/
├── .github/workflows/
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
- 支持顺序遍历日志、反向读取财务记录。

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

### 功能结构图

![error](./figures/bookstore_function.png)

## 5 数据库设计


| 文件名 | 用途 | 底层组件 | Key->Value |
| --- | --- | --- | --- |
| `users.dat` | 全部账户信息 | `RecordArray<Account>` | 无 |
| `users.idx` | 账户 UserID 索引 | `UnrolledMap<UserID, long long>` | `[userid]`->`index` |
| `books.dat` | 全部图书信息 | `RecordArray<Book>` | 无 |
| `books.idx` | 图书 ISBN 索引 | `UnrolledMap<ISBN, long long>` | `[ISBN]`->`index` |
| `name.idx` | 图书书名索引 | `UnrolledMap<Name, ISBN>` | `[name]`->`[ISBN]` |
| `author.idx` | 图书作者索引 | `UnrolledMap<Author, ISBN>` | `[author]`->`[ISBN]` |
| `keyword.idx` | 图书关键词索引 | `UnrolledMap<Keyword, ISBN>` | `[keyword]`->`[ISBN]` |
| `finance.dat` | 财务流水记录 | `RecordArray<FinanceRecord>` | 无 |
| `operation.dat` | 操作日志记录 | `RecordArray<OperationLog>` | 无 |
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

### books.dat 单条记录

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| isbn | `char[21]` | ISBN，`'\0'` 结尾，最大 20 字符，全局唯一 |
| name | `char[61]` | 书名，`'\0'` 结尾，最大 60 字符 |
| author | `char[61]` | 作者，`'\0'` 结尾，最大 60 字符 |
| keyword | `char[61]` | 关键词，`'\|'` 分隔，`'\0'` 结尾，最大 60 字符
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
| operation | `char[11]` | 操作类型枚举 |
| detail | `char[256]` | 操作详情文本 |

## 6 类、结构体设计

下面列举项目所定义的结构体、类及其公开接口：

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
    char name[61]     = {};
    char author[61]   = {};
    char keyword[61]  = {};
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
    char detail[301]   = {};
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
struct Name {
    char name[61] = {};
    bool operator<(const Name &o) const {
        return strcmp(name, o.name) < 0;
    }
    bool operator==(const Name &o) const {
        return strcmp(name, o.name) == 0;
    }
};
struct Author {
    char author[61] = {};
    bool operator<(const Author &o) const {
        return strcmp(author, o.author) < 0;
    }
    bool operator==(const Author &o) const {
        return strcmp(author, o.author) == 0;
    }
};
struct Keyword {
    char keyword[61] = {};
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

enum class BookCommandType {
    SHOW, BUY, SELECT, MODIFY, IMPORT
};

namespace BookMask {
    constexpr unsigned int ISBN     = 1u << 0;
    constexpr unsigned int NAME     = 1u << 1;
    constexpr unsigned int AUTHOR   = 1u << 2;
    constexpr unsigned int KEYWORD  = 1u << 3;
    constexpr unsigned int QUANTITY = 1u << 4;
    constexpr unsigned int PRICE    = 1u << 5;
};

struct BookCommand {
    BookCommandType type  = BookCommandType::SHOW;
    unsigned int mask    = 0;
    char isbn[21]        = {};
    char name[61]        = {};
    char author[61]      = {};
    char keyword[61]     = {};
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

// ========== BookCommand ==========

enum class BookCommandType {
    SHOW, BUY, SELECT, MODIFY, IMPORT
};

namespace BookMask {
    constexpr unsigned int ISBN     = 1u << 0;
    constexpr unsigned int NAME     = 1u << 1;
    constexpr unsigned int AUTHOR   = 1u << 2;
    constexpr unsigned int KEYWORD  = 1u << 3;
    constexpr unsigned int QUANTITY = 1u << 4;
    constexpr unsigned int PRICE    = 1u << 5;
};

struct BookCommand {
    BookCommandType type  = BookCommandType::SHOW;
    unsigned int mask    = 0;
    char isbn[21]        = {};
    char name[61]        = {};
    char author[61]      = {};
    char keyword[61]     = {};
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
    SHOW_FINANCE,
    LOG,
    REPORT_FINANCE,
    REPORT_EMPLOYEE
};

namespace LogMask {
    const unsigned int COUNT = 1u << 0;
}

struct LogCommand {
    LogCommandType type  = LogCommandType::SHOW_FINANCE;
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