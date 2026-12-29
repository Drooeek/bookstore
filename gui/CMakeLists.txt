add_executable(bookstore_gui 
    src/main.cpp 
    src/Backend.cpp 
    src/Window.cpp
)
target_include_directories(bookstore_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(bookstore_gui PRIVATE 
    bookstore_core 
    Qt6::Widgets
)
