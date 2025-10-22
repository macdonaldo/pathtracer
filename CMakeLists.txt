cmake_minimum_required(VERSION 3.15)

project(path_tracer LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

add_executable(path_tracer 
    camera.h
    color.h
    hittable_list.h
    hittable.h
    interval.h
    main.cpp
    math.h
    ray.h
    sphere.h
    vec.h
)

set_property(TARGET path_tracer PROPERTY CXX_STANDARD 23)
