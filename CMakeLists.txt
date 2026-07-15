cmake_minimum_required(VERSION 3.5)

project(server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_library(MYSQL_CONNECTOR_LIB NAMES mysqlcppconnx REQUIRED)
find_package(tomlplusplus CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(cli CONFIG REQUIRED)
find_package(cryptopp CONFIG REQUIRED)
find_package(cpp-jwt CONFIG REQUIRED)
find_package(unofficial-uwebsockets CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} PRIVATE
        cryptopp::cryptopp
        cpp-jwt::cpp-jwt
        unofficial::uwebsockets::uwebsockets
        spdlog::spdlog
        tomlplusplus::tomlplusplus
        cli::cli
        ${MYSQL_CONNECTOR_LIB}
)