cmake_minimum_required(VERSION 4.0)
project(untitled12)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled12 main.cpp
        Imagen.cpp
        Imagen.h
        stb_implementation.cpp
        stb_image.h
        stb_image_write.h
        Subregion.cpp
        Subregion.h
        Sistema.cpp
        Sistema.h
        Vista.cpp
        Vista.h
)
