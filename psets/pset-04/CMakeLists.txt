cmake_minimum_required(VERSION 3.16)
project(Invasores LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra)

option(CON_SANITIZERS "AddressSanitizer y UndefinedBehaviorSanitizer" OFF)
option(CON_TSAN "ThreadSanitizer" OFF)

if(CON_SANITIZERS)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()
if(CON_TSAN)
  add_compile_options(-fsanitize=thread -fno-omit-frame-pointer)
  add_link_options(-fsanitize=thread)
endif()

enable_testing()
find_package(GTest QUIET)
if(NOT GTest_FOUND)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(GTEST REQUIRED gtest_main)
endif()

add_library(invasores_logica src/juego.cpp src/nivel.cpp src/entidades.cpp)
target_include_directories(invasores_logica PUBLIC src)

add_executable(invasores src/main.cpp src/modo_terminal.cpp)
target_link_libraries(invasores PRIVATE invasores_logica pthread)

add_executable(simulacion src/simulacion.cpp)
target_link_libraries(simulacion PRIVATE invasores_logica pthread)

add_executable(pruebas tests/pruebas.cpp)
target_link_libraries(pruebas PRIVATE invasores_logica GTest::gtest GTest::gtest_main pthread)
if(NOT CON_TSAN)
  gtest_discover_tests(pruebas)
else()
  add_test(NAME pruebas_tsan COMMAND pruebas)
endif()
