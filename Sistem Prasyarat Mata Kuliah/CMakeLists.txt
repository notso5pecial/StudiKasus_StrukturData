cmake_minimum_required(VERSION 3.16)
project(GraphTabDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(graphtab_demo
    main.cpp
    graphtab.h
    graphtab.cpp
    graph.h
    matakuliah.h
    matakuliah.cpp
    searching.cpp
    searching.h
    searchtab.cpp
    searchtab.h
    sorting.cpp
    sorting.h
    sorttab.cpp
    sorttab.h
)

target_link_libraries(graphtab_demo PRIVATE Qt6::Widgets)