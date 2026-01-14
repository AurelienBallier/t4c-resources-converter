cmake_minimum_required(VERSION 3.10)
project(t4c_converter)

set(CMAKE_CXX_STANDARD 11)

# Platform detection
if(WIN32)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_definitions(-DPLATFORM_WINDOWS)
elseif(UNIX)
    add_definitions(-DPLATFORM_UNIX)
endif()

set(SOURCE_FILES
        src/vsfi_create_hash.cpp
        src/vsfi_hash.cpp
        src/vsfi_indexage_pal.cpp
        src/vsfi_indexage_rep.cpp
        src/vsfi_indexage_spr.cpp
        src/vsfi_palettes.cpp
        src/vsfi_read_sprite.cpp
        src/vsfi_save_png.cpp
        src/vsfi_sprites.cpp
        src/vsfinterface.cpp
        src/lodepng.cpp
        src/extraction_maps_conv.cpp
        src/extraction_maps.cpp
        src/extraction_sons.cpp
        src/extraction_sprites.cpp
        src/t4c_converter.cpp)

include_directories(${CMAKE_SOURCE_DIR}/include/)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})