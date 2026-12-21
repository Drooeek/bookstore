cmake_minimum_required(VERSION 3.10)
project(BasicInterpreter)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加调试标志
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

# 包含目录
include_directories(include)

# 开启导出
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 源文件
set(SOURCES
    src/main.cpp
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

# 创建可执行文件
add_executable(code ${SOURCES})

# 设定数据文件路径
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
file(MAKE_DIRECTORY "${DATA_DIR}")
target_compile_definitions(code PRIVATE DATA_DIR="${DATA_DIR}")
