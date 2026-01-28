cmake_minimum_required(VERSION 3.16)

project(pdf_avion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/fuentes/main.cpp")
    message(FATAL_ERROR "No se encontró la carpeta de fuentes (/opt/pdf/fuentes).")
endif()

set(PDF_SOURCES
    fuentes/main.cpp
    fuentes/display.cpp
)
set(PDF_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/fuentes")

add_executable(pdf_avion ${PDF_SOURCES})

target_include_directories(pdf_avion
    PRIVATE
        ${SDL2_INCLUDE_DIRS}
        ${PDF_INCLUDE_DIR}
)

target_link_libraries(pdf_avion
    PRIVATE
        ${SDL2_LIBRARIES}
)

set_target_properties(pdf_avion PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/comp"
)
