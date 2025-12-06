cmake_minimum_required(VERSION 3.16)

project(qt-completer)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets )
add_executable(${PROJECT_NAME}
               src/main.cpp
        src/TerminalWidget.cpp
        src/TerminalWidget.h
        src/TerminalWidget.ui
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt::Widgets )
