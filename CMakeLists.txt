cmake_minimum_required(VERSION 3.16)
project(AspirasiMahasiswa VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(AspirasiMahasiswa
    src/main.cpp
    # --- GUI (Qt) ---
    src/gui/mainwindow.h
    src/gui/mainwindow.cpp
    # --- logika (tanpa Qt) ---
    src/logika/data.h src/logika/data.cpp
    src/logika/utilitas.h src/logika/utilitas.cpp
    src/logika/masalah.h src/logika/masalah.cpp
    src/logika/validasi.h src/logika/validasi.cpp
    src/logika/penyimpanan.h src/logika/penyimpanan.cpp
    src/logika/aspirasi.h src/logika/aspirasi.cpp
)

# Semua #include relatif terhadap folder src/, mis. "logika/data.h"
target_include_directories(AspirasiMahasiswa PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(AspirasiMahasiswa PRIVATE Qt6::Widgets)

set_target_properties(AspirasiMahasiswa PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
