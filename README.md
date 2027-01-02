# Bookstore — 书店管理系统

<p align="center">
  <strong>基于 C++17 的模块化书店管理系统</strong>
  <br>
  <sub>SJTU ACM 班 2026 级程序设计课程大作业</sub>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus" alt="C++17">
  <img src="https://img.shields.io/badge/Qt-6-41CD52?logo=qt" alt="Qt6">
  <img src="https://img.shields.io/badge/CMake-3.10%2B-064F8C?logo=cmake" alt="CMake">
  <img src="https://img.shields.io/badge/Platform-Cross--platform-lightgrey" alt="Cross-platform">
</p>

---

## 目录

* [1. 项目简介](#1-项目简介)
* [2. 功能特性](#2-功能特性)
* [3. 用户权限体系](#3-用户权限体系)
* [4. 系统架构](#4-系统架构)
* [5. 项目结构](#5-项目结构)
* [6. 技术实现](#6-技术实现)
* [7. 环境要求](#7-环境要求)
* [8. 编译与运行](#8-编译与运行)
* [9. 数据存储](#9-数据存储)
* [10. 命令行使用](#10-命令行使用)
* [11. 图形界面使用](#11-图形界面使用)
* [12. 项目文档](#12-项目文档)
* [13. 开发与维护](#13-开发与维护)

---

## 1. 项目简介

Bookstore 是一个使用 C++17 开发的书店管理系统，面向顾客、销售人员和店长，提供图书检索、图书购买、库存管理、账户管理及经营数据查询等功能。

项目采用模块化设计，将系统划分为数据解析、命令处理、业务管理和用户交互等部分。

系统提供两种交互方式：

* **CLI（Command Line Interface）：** 通过命令行输入指令完成业务操作。
* **GUI（Graphical User Interface）：** 基于 Qt 6 Widgets 构建桌面图形界面，通过按钮和输入对话框完成业务操作。

两种交互方式共享同一套核心后端逻辑和数据存储，不重复实现业务功能。

### 项目目标

* 实践 C++ 面向对象程序设计。
* 掌握模块化软件工程开发方法。
* 实现块状链表等基础数据结构。
* 理解文件持久化与数据管理。
* 实现用户权限控制和嵌套登录。
* 使用 CMake 管理多目标 C++ 工程。
* 通过 Qt 学习图形化应用开发与前后端分离。

## 2. 功能特性

### 2.1 账户管理

* 用户注册。
* 用户登录与注销。
* 嵌套登录（Login Stack）。
* 用户密码修改。
* 创建新账户。
* 重置账户密码。
* 删除账户。
* 基于权限等级的访问控制。

### 2.2 图书管理

* 查看全部图书。
* 按 ISBN 检索图书。
* 按书名检索图书。
* 按作者检索图书。
* 按关键词检索图书。
* 购买图书。
* 选择或创建图书记录。
* 修改 ISBN、书名、作者、关键词及价格。
* 图书进货与库存更新。

### 2.3 财务管理

* 查看全部历史交易的收入与支出。
* 查看最近 N 笔交易的财务汇总。
* 生成财务报告。
* 记录图书销售与进货交易。

### 2.4 日志管理

* 记录账户及系统操作。
* 记录图书交易。
* 查询完整操作日志。
* 生成员工工作情况报告。
* 按员工组织操作记录。

### 2.5 图形界面

GUI 基于 Qt 6 Widgets 实现，提供：

* 英文和简体中文切换。
* 根据当前用户权限显示操作。
* 登录、注册和注销。
* 通用参数输入对话框。
* 密码输入隐藏。
* 删除账户二次确认。
* 后端结果展示。
* 异常提示。
* 与 CLI 共享后端业务逻辑。

## 3. 用户权限体系

系统采用四级权限体系。

| 用户类型  | 权限等级 | 功能范围                |
| ----- | ---: | ------------------- |
| 游客    |    0 | 登录、注册               |
| 顾客    |    1 | 查询图书、购买图书、修改密码      |
| 员工    |    3 | 顾客功能、创建账户、图书管理、进货   |
| 超级管理员 |    7 | 全部功能、账户管理、财务报告、日志查询 |

权限等级越高，可使用的功能越多。

### 3.1 嵌套登录

系统使用登录栈管理用户会话。

允许多个账户同时处于登录状态，也允许同一个账户重复登录。

例如：

```text
su root sjtu
su alice 123456
```

此时登录栈为：

```text
root
alice
```

当前操作用户为栈顶的 `alice`。

执行：

```text
logout
```

之后，`alice` 退出登录，当前用户恢复为 `root`。

每个登录会话独立保存其选中的图书信息。

## 4. 系统架构

项目采用分层、模块化设计。

```text
                 User Interface
                       |
              +--------+--------+
              |                 |
             CLI               GUI
              |                 |
              |            Backend Adapter
              |                 |
              +--------+--------+
                       |
                 bookstore_core
                       |
          +------------+------------+
          |            |            |
        Parser       Commands     Manager
          |            |            |
          +------------+------------+
                       |
                 Data Persistence
                       |
                  Local Files
```

### 4.1 用户交互层

负责接收用户输入、组织命令参数和展示执行结果。

* CLI：负责终端输入输出。
* GUI：负责 Qt 控件、输入对话框、权限相关界面及结果展示。

### 4.2 GUI Backend Adapter

GUI 通过 `Backend` 类连接核心后端。

主要职责：

* 将 Qt 输入转换为后端命令参数。
* 调用原有 Parser 和 Commands。
* 访问用户、图书及日志管理器。
* 捕获后端输出并转换为 Qt 字符串。
* 维护 GUI 所需的登录栈和当前选书状态。

GUI 不直接实现账户、图书和日志的业务规则。

### 4.3 Parser 层

负责解析用户输入的命令，将字符串参数转换成对应的命令结构。

主要模块：

* `UserParser`
* `BookParser`
* `LogParser`

### 4.4 Commands 层

负责根据命令类型组织业务操作，并调用相应的 Manager。

主要模块：

* `UserCommands`
* `BookCommands`
* `LogCommands`

### 4.5 Manager 层

负责系统核心业务及数据管理。

主要模块：

* `UsersManager`
* `BooksManager`
* `LogsManager`

### 4.6 数据存储层

负责账户、图书和日志等信息的持久化。

系统使用本地文件保存数据，而不是将全部业务数据长期保存在内存中。

## 5. 项目结构

```text
bookstore/
├── include/
│   ├── parser/
│   │   ├── UserParser.hpp
│   │   ├── BookParser.hpp
│   │   └── LogParser.hpp
│   │
│   ├── commands/
│   │   ├── UserCommands.hpp
│   │   ├── BookCommands.hpp
│   │   └── LogCommands.hpp
│   │
│   ├── manager/
│   │   ├── UsersManager.hpp
│   │   ├── BooksManager.hpp
│   │   └── LogsManager.hpp
│   │
│   ├── utils/
│   │   ├── DataPath.hpp
│   │   ├── Error.hpp
│   │   ├── UnrolledMap.hpp
│   │   ├── RecordArray.hpp
│   │   ├── Utf8.hpp
│   │   └── Utils.hpp
│   │
│   ├── Key.hpp
│   └── Model.hpp
│
├── src/
│   ├── parser/
│   ├── commands/
│   ├── manager/
│   └── main.cpp
│
├── gui/
│   ├── include/
│   │   ├── Backend.hpp
│   │   └── Window.hpp
│   │
│   ├── src/
│   │   ├── Backend.cpp
│   │   ├── Window.cpp
│   │   └── main.cpp
│   │
│   └── CMakeLists.txt
│
├── data/
├── docs/
├── CMakeLists.txt
├── .clang-format
├── .gitignore
├── clean.sh
├── run_tests
├── 业务要求.md
├── 标准要求.md
├── Bonus.md
└── README.md
```

### 主要目录说明

| 路径                  | 职责           |
| ------------------- | ------------ |
| `include/parser/`   | 命令解析器声明      |
| `include/commands/` | 命令执行模块声明     |
| `include/manager/`  | 核心业务管理模块声明   |
| `include/utils/`    | 数据结构、异常及通用工具 |
| `src/parser/`       | 命令解析实现       |
| `src/commands/`     | 命令执行实现       |
| `src/manager/`      | 业务管理实现       |
| `gui/include/`      | GUI 头文件      |
| `gui/src/`          | GUI 实现       |
| `data/`             | 本地数据文件       |
| `docs/`             | 项目文档         |

## 6. 技术实现

### 6.1 开发技术

| 技术           | 用途        |
| ------------ | --------- |
| C++17        | 项目主体开发语言  |
| Qt 6 Widgets | 桌面图形界面    |
| CMake        | 项目构建与目标管理 |
| STL          | 基础容器及通用工具 |
| 文件 I/O       | 数据持久化     |
| Git          | 版本管理      |

### 6.2 核心数据结构

项目实现并使用了自定义数据结构，包括：

* `UnrolledMap`：块状链表相关数据结构，用于图书及索引管理。
* `RecordArray`：记录数组相关数据结构，用于日志记录管理。

这些结构服务于核心业务模块，避免将全部主体数据简单地存放在普通内存容器中。

### 6.3 异常处理

项目通过统一的 `Error` 异常类型处理业务错误。

Parser、Commands 和 Manager 在发生非法操作时可以抛出异常，由上层交互模块负责捕获并向用户反馈。

### 6.4 GUI 与后端解耦

GUI 的入口为：

```text
gui/src/main.cpp
```

窗口逻辑由：

```text
gui/src/Window.cpp
```

实现。

后端适配由：

```text
gui/src/Backend.cpp
```

实现。

GUI 调用后端时，不需要直接重新实现图书库存、账户权限或日志处理规则。

这种设计使得 CLI 和 GUI 可以复用同一套核心逻辑。

## 7. 环境要求

### 7.1 必需软件

| 软件      | 要求          |
| ------- | ----------- |
| C++ 编译器 | 支持 C++17    |
| CMake   | 3.10 或更高版本  |
| Qt      | Qt 6        |
| Qt 模块   | Qt6 Widgets |
| Git     | 用于克隆仓库      |

推荐使用：

* GCC
* Clang
* MinGW
* MSVC

### 7.2 Linux 安装依赖

Ubuntu / Debian：

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    git \
    qt6-base-dev \
    fonts-noto-cjk
```

### 7.3 Windows

推荐安装：

1. Git
2. CMake
3. Qt 6
4. MinGW-w64 或 MSVC

注意 Qt Kit 与 C++ 编译器必须保持兼容。

### 7.4 macOS

可以使用 Homebrew：

```bash
brew install cmake qt
```

如有需要，可通过 `CMAKE_PREFIX_PATH` 指定 Qt 安装目录。

## 8. 编译与运行

### 8.1 获取源码

```bash
git clone https://github.com/Drooeek/bookstore.git

cd bookstore
```

### 8.2 创建构建目录

```bash
cmake -S . -B build
```

### 8.3 编译项目

```bash
cmake --build build -j
```

默认构建：

* `code`：命令行版本。
* `bookstore_gui`：Qt 图形界面版本。

### 8.4 运行 CLI

Linux：

```bash
./build/code
```

Windows：

```powershell
.\build\code.exe
```

### 8.5 运行 GUI

Linux：

```bash
./build/gui/bookstore_gui
```

Windows：

```powershell
.\build\gui\bookstore_gui.exe
```

具体可执行文件路径可能随构建生成器和配置不同而变化。

### 8.6 单独构建 GUI

```bash
cmake --build build --target bookstore_gui -j
```

### 8.7 关闭 GUI 构建选项

```bash
cmake -S . -B build \
    -DBUILD_BOOKSTORE_GUI=OFF
```

然后：

```bash
cmake --build build -j
```

注意：当前根目录 CMakeLists 在选项判断之前查找 Qt6 Widgets，因此关闭 GUI 目标并不意味着当前配置完全不需要安装 Qt6。

### 8.8 Qt Creator

也可以直接使用 Qt Creator：

1. 打开 Qt Creator。
2. 选择 Open Project。
3. 打开项目根目录的 `CMakeLists.txt`。
4. 选择与 Qt6 匹配的编译套件。
5. 等待 CMake 配置完成。
6. 选择 `bookstore_gui` 或 `code` 作为运行目标。
7. 编译并运行。

## 9. 数据存储

系统使用本地文件实现数据持久化。

根目录 CMake 配置：

```cmake
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
file(MAKE_DIRECTORY "${DATA_DIR}")
```

核心后端通过编译定义获得数据目录：

```cmake
target_compile_definitions(
    bookstore_core
    PUBLIC DATA_DIR="${DATA_DIR}"
)
```

### 数据管理原则

* 账户数据持久化保存。
* 图书数据持久化保存。
* 日志及交易记录持久化保存。
* CLI 和 GUI 共享同一套核心数据。
* 程序正常退出不会自动清除数据。

### 数据备份

建议在程序关闭后备份整个 `data/` 目录：

```bash
cp -r data data_backup
```

恢复时，应先关闭程序，再将备份数据恢复到对应目录。

不要在程序运行期间手动修改数据文件。

## 10. 命令行使用

CLI 通过终端输入命令。

### 10.1 账户命令

```text
su [UserID] [Password]
logout
register [UserID] [Password] [Username]
passwd [UserID] [CurrentPassword] [NewPassword]
useradd [UserID] [Password] [Privilege] [Username]
delete [UserID]
```

### 10.2 图书命令

```text
show

show -ISBN=[ISBN]
show -name="[BookName]"
show -author="[Author]"
show -keyword="[Keyword]"

buy [ISBN] [Quantity]

select [ISBN]

modify -ISBN=[ISBN]
modify -name="[BookName]"
modify -author="[Author]"
modify -keyword="[Keyword]"
modify -price=[Price]

import [Quantity] [TotalCost]
```

`show` 支持一个筛选条件；`modify` 支持一个或多个不同的修改字段。

### 10.3 财务与日志命令

```text
show finance
show finance [Count]

report finance
report employee

log
```

### 10.4 退出

```text
quit
```

或者：

```text
exit
```

具体命令格式、参数限制及权限要求以 `标准要求.md` 为准。

## 11. 图形界面使用

GUI 使用 Qt 6 Widgets 实现。

### 11.1 启动界面

启动程序后进入主窗口。

用户可以切换界面语言，并通过 Sign in 和 Register 进行登录与注册。

### 11.2 登录与注册

点击对应按钮后，系统通过输入对话框收集参数。

密码输入使用隐藏模式。

登录成功后，根据当前用户权限重建操作界面。

### 11.3 图书操作

顾客及以上权限可以查询和购买图书。

员工及以上权限可以选择图书、修改图书信息和进货。

### 11.4 管理员功能

超级管理员可以进行账户管理、财务查询和日志查询。

### 11.5 输出与错误提示

正常执行结果显示在右侧输出区域。

业务错误通过提示框反馈。

GUI 直接展示后端返回的文本，不在前端额外设置日志白名单。

### 11.6 前后端关系

GUI 不直接修改数据文件，而是通过 `Backend` 适配层调用核心业务模块。

因此，GUI 与 CLI 共享账户、图书和日志数据。

## 12. 项目文档

项目文档集中存放于 `docs/` 目录。

建议重点阅读：

| 文档               | 内容             |
| ---------------- | -------------- |
| `README.md`      | 项目整体介绍与快速开始    |
| `业务要求.md`        | 业务需求与功能范围      |
| `标准要求.md`        | 命令格式、权限及具体业务规则 |
| `Bonus.md`       | 扩展功能要求         |
| `docs/系统安装手册.md` | 软件安装、编译与运行     |
| `docs/用户手册.md`   | GUI 功能与操作说明    |

如果希望了解项目设计细节，建议先阅读业务要求和标准要求，再阅读各模块源码。

## 13. 开发与维护

### 13.1 代码风格

项目使用 `.clang-format` 统一 C++ 代码格式。

修改代码后建议运行：

```bash
clang-format -i \
    src/**/*.cpp \
    include/**/*.hpp \
    gui/src/*.cpp \
    gui/include/*.hpp
```

具体格式化范围可以根据实际修改文件调整。

### 13.2 Git 工作流

建议使用清晰的提交信息：

```text
feat: add book search support
fix: handle invalid login arguments
refactor: simplify backend adapter
docs: improve user manual
style: format GUI source files
```

避免使用 `update`、`bugfix` 等缺乏具体信息的提交说明。

### 13.3 测试

项目提供 `run_tests` 脚本。

在完成 CLI 编译后，可以根据测试脚本的使用要求运行：

```bash
./run_tests
```

如果测试脚本需要外部测试数据，请按照课程提供的数据包配置测试环境。

测试前建议备份重要数据。

### 13.4 清理构建文件

项目提供 `clean.sh` 用于清理相关构建产物。

执行前请先检查脚本内容，确认不会误删需要保留的数据。

---

## 项目声明

本项目为 SJTU ACM 班 2026 级程序设计课程大作业。

项目实现过程中注重模块化设计、数据结构实践、代码规范及软件工程开发流程。

欢迎通过 GitHub Issues 或 Pull Requests 交流项目问题和改进建议。

**Repository:** https://github.com/Drooeek/bookstore
