# Configuracion de CMake del promedio movil.
#
#     cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
#     cmake --build build
#     ctest --test-dir build --output-on-failure
#
# Con sanitizers, en otra carpeta de compilacion:
#     cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCON_SANITIZERS=ON
#     cmake --build build-asan

cmake_minimum_required(VERSION 3.20)
project(PromedioMovil LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CON_SANITIZERS "Compilar con AddressSanitizer y UBSan" OFF)
if(CON_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

add_executable(promedios main.cpp)
target_compile_options(promedios PRIVATE -Wall -Wextra)

find_package(GTest REQUIRED)
add_executable(pruebas test_lecturas.cpp)
target_compile_options(pruebas PRIVATE -Wall -Wextra)
target_link_libraries(pruebas PRIVATE GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(pruebas)
