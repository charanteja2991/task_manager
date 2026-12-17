# Created by and for Qt Creator This file was created for editing the project sources only.
# You may attempt to use it for building too, by modifying this file here.

cmake_minimum_required(VERSION 3.5)
project(task_manager)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)




set (SRCS
    include/classes.hpp
    include/containers.hpp
    include/converts.hpp
    include/functions.hpp
    include/io.hpp
    include/logger.hpp
    include/command_functions.hpp
    src/classes.cpp
    src/containers.cpp
    src/converts.cpp
    src/functions.cpp
    src/io.cpp
    src/logger.cpp
    src/command_functions.cpp
    src/main.cpp
)


add_executable(${CMAKE_PROJECT_NAME} ${SRCS})
target_include_directories(task_manager PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
