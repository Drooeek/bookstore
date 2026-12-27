cmake_minimum_required(VERSION 3.10)
project(Bookstore)

# 查找 Qt6 Widgets 模块
find_package(Qt6 REQUIRED COMPONENTS Widgets)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含目录
include_directories(include)

# 设定数据文件路径
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
file(MAKE_DIRECTORY "${DATA_DIR}")

# 开启导出
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 核心后端
add_library(bookstore_core STATIC
    src/parser/UserParser.cpp
    src/parser/BookParser.cpp
    src/parser/LogParser.cpp
    src/commands/UserCommands.cpp
    src/commands/BookCommands.cpp
    src/commands/LogCommands.cpp
    src/manager/UsersManager.cpp
    src/manager/BooksManager.cpp
    src/manager/LogsManager.cpp
)
target_include_directories(bookstore_core PUBLIC include)
target_compile_definitions(bookstore_core PUBLIC DATA_DIR="${DATA_DIR}")

# 命令行版
add_executable(code src/main.cpp)
target_compile_definitions(code PRIVATE DATA_DIR="${DATA_DIR}")
target_link_libraries(code PRIVATE bookstore_core)

# GUI 版
add_executable(bookstore_gui
    gui/main.cpp
)
target_link_libraries(bookstore_gui PRIVATE bookstore_core Qt6::Widgets)