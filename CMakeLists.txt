cmake_minimum_required(VERSION 3.22)
project(LinkList)
if(MSVC)
    add_compile_options(/utf-8)
elseif(MINGW)
    add_compile_options(
        -finput-charset=UTF-8
        -fexec-charset=UTF-8
        -include
        "${CMAKE_CURRENT_SOURCE_DIR}/ConsoleUtf8.h"
    )
endif()

set(CMAKE_CXX_STANDARD 14)
add_executable(LinkList01 LinkList01.cpp)
add_executable(LinkList02 LinkList02.cpp)
add_executable(LinkList03 LinkList03.cpp)
add_executable(LinkList04 LinkList04.cpp)