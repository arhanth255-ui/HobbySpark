cmake_minimum_required(VERSION 3.21)
project(HobbySpark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(HobbySpark
    main.cpp
    MainWindow.cpp
    MainWindow.h
    Tree.cpp
    Tree.h
)

target_link_libraries(HobbySpark PRIVATE Qt6::Widgets)
