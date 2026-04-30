cmake_minimum_required(VERSION 3.25)
project(GraphDistribution C)

include_directories(src)

add_executable(graph_app src/main.c src/graph_distributor.c)
