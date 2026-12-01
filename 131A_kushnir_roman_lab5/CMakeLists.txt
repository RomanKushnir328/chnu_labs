cmake_minimum_required(VERSION 3.16)

project(MyArrayProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) 

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall         
        -Wextra      
        -Wpedantic     
        -fdiagnostics-color=always 
    )
endif()


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(131a_kushnir_roman_lab5_app
    main.cpp
    data_processor.cpp
)
