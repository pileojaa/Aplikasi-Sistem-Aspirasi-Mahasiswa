cmake_minimum_required(VERSION 3.16)
project(AspirasiMahasiswa VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(AspirasiMahasiswa
    src/app/main.cpp
    # --- GUI (Qt) ---
    src/ui/mainwindow.h
    src/ui/mainwindow.cpp
    # --- logika (tanpa Qt) ---
    src/core/data.h src/core/data.cpp
    src/core/utilitas.h src/core/utilitas.cpp
    src/core/masalah.h src/core/masalah.cpp
    src/core/validasi.h src/core/validasi.cpp
    src/core/penyimpanan.h src/core/penyimpanan.cpp
    src/core/aspirasi.h src/core/aspirasi.cpp
)

# Semua #include relatif terhadap folder src/, mis. "core/data.h"
target_include_directories(AspirasiMahasiswa PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(AspirasiMahasiswa PRIVATE Qt6::Widgets)

set_target_properties(AspirasiMahasiswa PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
