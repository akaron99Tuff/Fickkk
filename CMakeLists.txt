cmake_minimum_required(VERSION 3.21)

project(ThumbsUp VERSION 1.0.0)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK. Set the GEODE_SDK environment variable.")
endif()

include($ENV{GEODE_SDK}/cmake/Geode.cmake)

file(GLOB_RECURSE SOURCES src/*.cpp)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

setup_geode_mod(${PROJECT_NAME})
