cmake_minimum_required(VERSION 3.22.1)
project("helloclib")

add_library(helloclib SHARED
        native-lib.c
        game-logic.c)

find_library(log-lib log)

target_link_libraries(helloclib ${log-lib} m)
