
cmake_minimum_required(VERSION 3.25)

project(th256 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Buscar todos los headers recursivamente
file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/include/*.h"
        "${CMAKE_SOURCE_DIR}/include/*.hpp"
)

# Obtener todos los directorios de headers
set(HEADER_DIRS
        "${CMAKE_SOURCE_DIR}/include"
)

foreach(HEADER ${HEADER_FILES})
    get_filename_component(HEADER_DIR ${HEADER} DIRECTORY)
    list(APPEND HEADER_DIRS ${HEADER_DIR})
endforeach()

list(REMOVE_DUPLICATES HEADER_DIRS)

# Archivos fuente
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_SOURCE_DIR}/src/*.c"
)

# Crear ejecutable
add_executable(th256 ${SOURCES}
        include/editor/editor_drop.h
        include/editor/editor_sh.h
        include/editor/editor_ecl.h
        include/own/ecl.h
        include/editor/editor_file.h
        src/boss.cpp
        include/own/boss.h
        include/editor/editor_file_sh.h
        include/own/mvPath.h
        include/editor/editor_mv.h)

# Directorios de headers
target_include_directories(th256 PRIVATE
        ${HEADER_DIRS}
)

# Directorios de librerías
target_link_directories(th256 PRIVATE
        "${CMAKE_SOURCE_DIR}/lib"
)

# Librerías externas
target_link_libraries(th256 PRIVATE
        glfw3
        opengl32
)
if(MSVC)
    target_link_options(th256 PRIVATE
            $<$<CONFIG:Debug>:/DEBUG>
    )
endif()