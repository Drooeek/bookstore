# Bookstore 书店管理系统

# 系统安装手册

**项目名称：** Bookstore 书店管理系统
**开发语言：** C++17
**图形界面框架：** Qt 6 Widgets
**构建工具：** CMake
**版本依据：** GitHub 仓库 `main` 分支
**仓库地址：** https://github.com/Drooeek/bookstore

---

## 1. 项目简介

Bookstore 是一个基于 C++ 实现的书店管理系统，主要面向顾客、员工和超级管理员，提供账户管理、图书管理、图书交易和日志查询等功能。

项目同时提供两种交互方式：

* **命令行版本（CLI）：** 通过终端输入命令完成操作。
* **图形界面版本（GUI）：** 基于 Qt 6 Widgets 实现，通过按钮、输入对话框和文本输出区域完成操作。

GUI 复用原有后端业务逻辑，不重新实现账户、图书和日志管理功能。两种程序通过同一个 `bookstore_core` 静态库连接到相同的核心业务模块。

## 2. 运行环境要求

### 2.1 硬件要求

普通个人计算机即可运行，无特殊硬件要求。

### 2.2 软件要求

| 软件      | 要求                      |
| ------- | ----------------------- |
| 操作系统    | Linux / Windows / macOS |
| C++ 编译器 | 支持 C++17 的编译器           |
| CMake   | 建议 3.16 或更高版本           |
| Qt      | Qt 6                    |
| Qt 模块   | Qt6 Widgets             |
| Git     | 用于获取项目源码                |

推荐使用 GCC 或 Clang 编译器。

GUI 主程序使用 `QApplication`，并通过 Qt Widgets 模块构建。

### 2.3 字体

GUI 的入口程序设置了：

```cpp
QApplication::setFont(QFont("Noto Sans CJK SC", 10));
```

建议安装 Noto Sans CJK SC 字体，以获得更好的中文显示效果。

Linux 用户可以安装：

```bash
sudo apt update
sudo apt install fonts-noto-cjk
```

如果系统没有该字体，Qt 会尝试使用系统可用的替代字体。

## 3. 获取项目源码

使用 Git 克隆仓库：

```bash
git clone https://github.com/Drooeek/bookstore.git
```

进入项目目录：

```bash
cd bookstore
```

检查项目文件：

```bash
ls
```

主要目录结构如下：

```text
bookstore/
├── docs/
├── gui/
│   ├── include/
│   │   ├── Backend.hpp
│   │   └── Window.hpp
│   ├── src/
│   │   ├── Backend.cpp
│   │   ├── Window.cpp
│   │   └── main.cpp
│   └── CMakeLists.txt
├── include/
│   ├── parser/
│   ├── commands/
│   ├── manager/
│   ├── utils/
│   ├── Key.hpp
│   └── Model.hpp
├── src/
│   ├── parser/
│   ├── commands/
│   ├── manager/
│   └── main.cpp
├── data/
├── CMakeLists.txt
└── README.md
```

其中：

* `include/` 和 `src/`：实现系统主体逻辑。
* `gui/include/`：GUI 的头文件。
* `gui/src/`：GUI 的具体实现。
* `data/`：系统运行时使用的数据目录。
* `docs/`：项目文档。

## 4. 安装依赖

### 4.1 Ubuntu / Debian

安装编译工具、CMake、Git 和 Qt6 Widgets：

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    git \
    qt6-base-dev \
    fonts-noto-cjk
```

检查版本：

```bash
g++ --version
cmake --version
qmake6 --version
```

### 4.2 Windows

推荐使用 Qt 官方安装器安装 Qt 6。

需要准备：

1. 安装 Git。
2. 安装 CMake。
3. 安装支持 C++17 的编译器，例如 MinGW-w64 或 MSVC。
4. 安装与编译器匹配的 Qt 6。
5. 在 Qt 安装时勾选 Qt Widgets 对应组件。

确保 Qt 的 CMake 配置文件能够被 CMake 找到。

如果 Qt 安装路径没有加入环境变量，可以在配置项目时指定：

```bash
cmake -S . -B build ^
  -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
```

其中路径需要替换成实际 Qt 安装目录。

### 4.3 macOS

可以使用 Homebrew 安装：

```bash
brew install cmake qt
```

必要时配置 Qt 的安装路径：

```bash
cmake -S . -B build \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
```

## 5. 编译项目

### 5.1 进入项目根目录

确保当前目录下存在根目录 `CMakeLists.txt`。

### 5.2 创建构建目录

```bash
cmake -S . -B build
```

项目默认启用 GUI 构建选项：

```cmake
option(BUILD_BOOKSTORE_GUI "Build Qt GUI" ON)
```

因此正常情况下会同时配置 CLI 和 GUI 两个目标。

### 5.3 编译全部程序

```bash
cmake --build build -j
```

编译完成后，可以得到：

* `code`：命令行版本。
* `bookstore_gui`：图形界面版本。

具体可执行文件所在目录取决于生成器和构建配置。

### 5.4 仅编译 GUI

```bash
cmake --build build --target bookstore_gui -j
```

### 5.5 仅编译命令行版本

```bash
cmake --build build --target code -j
```

### 5.6 仅编译命令行版本（不安装 Qt）

如果只需要运行后端，可以关闭 GUI：

```bash
cmake -S . -B build-cli \
  -DBUILD_BOOKSTORE_GUI=OFF

cmake --build build-cli -j
```

这样可以避免在不需要图形界面的环境中查找 Qt6 Widgets。

## 6. 运行程序

### 6.1 运行 GUI

Linux：

```bash
./build/gui/bookstore_gui
```

如果使用多配置生成器，可能需要在 `Debug` 或 `Release` 子目录中寻找可执行文件。

Windows 和 macOS 请运行对应构建目录中的 `bookstore_gui` 可执行文件。

### 6.2 运行 CLI

Linux：

```bash
./build/code
```

Windows：

```powershell
.\build\code.exe
```

### 6.3 首次运行账户

根据项目业务要求，系统首次初始化时会创建超级管理员账户：

| 用户 ID | 初始密码 | 权限等级 |
| ----- | ---- | ---- |
| root  | sjtu | 7    |

建议首次登录后及时修改初始密码。

## 7. 数据存储说明

项目通过文件保存账户、图书及日志等数据。

根目录 CMake 配置：

```cmake
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
file(MAKE_DIRECTORY "${DATA_DIR}")
```

后端库通过编译定义获得数据目录：

```cmake
target_compile_definitions(
    bookstore_core
    PUBLIC DATA_DIR="${DATA_DIR}"
)
```

因此，正常构建时，数据目录指向源码仓库中的 `data/`。

**重要说明：**

1. GUI 和 CLI 共享同一个 `bookstore_core`。
2. 两种程序默认使用同一个数据目录。
3. 两种程序交替运行时可以访问之前保存的数据。
4. 不建议同时启动多个进程并对同一份数据进行写操作。
5. 备份数据时，应先关闭程序，再复制整个 `data/` 目录。

## 8. 常见问题

### 8.1 CMake 找不到 Qt6

可能出现：

```text
Could not find a package configuration file provided by Qt6
```

解决方法：

* 检查 Qt6 Widgets 是否安装。
* 检查 Qt 安装目录。
* 通过 `CMAKE_PREFIX_PATH` 指定 Qt 安装位置。

### 8.2 中文显示异常

检查是否安装 Noto Sans CJK SC。

Linux：

```bash
sudo apt install fonts-noto-cjk
```

重新启动 GUI。

### 8.3 GUI 无法启动

请检查：

* 是否成功编译 `bookstore_gui`。
* 是否存在 Qt 运行时依赖。
* Linux 环境是否具有图形桌面。
* Windows 环境是否能够找到 Qt 动态库。

### 8.4 数据没有保存

检查：

* `data/` 目录是否存在。
* 当前用户是否有读写权限。
* 程序是否正常完成操作。
* 是否在不同的构建目录中使用了不同的数据路径。

## 9. 卸载

程序不需要特殊安装步骤。

关闭程序后，可以删除构建目录：

```bash
rm -rf build
```

如果只想清除编译产物，保留用户数据即可。

**注意：不要随意删除 `data/` 目录，否则会丢失已经保存的账户、图书和日志信息。**

---

**系统安装手册结束**
