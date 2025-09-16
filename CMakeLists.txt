cmake_minimum_required(VERSION 3.16)
project(logbook)

add_library(logbook STATIC
    src/logbook.c
)

target_include_directories(logbook PUBLIC include)
