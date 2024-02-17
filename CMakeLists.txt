cmake_minimum_required(VERSION 3.26)
project(cloner)

set(CMAKE_CXX_STANDARD 20)
set(THREADS_PREFER_PTHREAD_FLAG ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Core Gui Widgets REQUIRED)
find_package(nlohmann_json 3.7.3 REQUIRED)

set(LIBCLONER_SOURCES
        src/Cloner.cpp)
set(LIBCLONER_HEADERS
        src/Cloner.h)
add_library(cloner STATIC
        ${LIBCLONER_SOURCES}
        ${LIBCLONER_HEADERS})
target_link_libraries(cloner nlohmann_json::nlohmann_json)

add_executable(app main.cpp
        src/MainWindow.cpp
        src/MainWindow.h)
target_include_directories(app PRIVATE src)
target_link_libraries(app Qt5::Core Qt5::Widgets Qt5::Gui nlohmann_json::nlohmann_json cloner)

find_package(Catch2 3 REQUIRED PATHS vendor/prefix/)
add_executable(tests tests/test_cloner.cpp)
target_include_directories(tests PUBLIC src)
target_link_libraries(tests PUBLIC Catch2::Catch2WithMain cloner)
