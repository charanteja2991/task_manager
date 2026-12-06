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
    classes.cpp
    classes.hpp
    converts.cpp
    converts.hpp
    functions.cpp
    functions.hpp
    io.cpp
    io.hpp
    logger.cpp
    logger.hpp
    main.cpp
    containers.hpp
    containers.cpp
)


add_executable(${CMAKE_PROJECT_NAME} ${SRCS})

