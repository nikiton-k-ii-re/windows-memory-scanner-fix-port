cmake_minimum_required(VERSION 4.2)
project(memory_scanner)

set(CMAKE_CXX_STANDARD 20)

add_executable(memory_scanner
        main.cpp
        MemoryUtils.cpp
        Scanner.cpp
        Menu.cpp
)

if(WIN32)
    target_compile_definitions(memory_scanner PRIVATE NOMINMAX)
endif()

if(MSVC)
    target_compile_options(memory_scanner PRIVATE /utf-8)
endif()
