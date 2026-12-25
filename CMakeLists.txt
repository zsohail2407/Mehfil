cmake_minimum_required(VERSION 3.16)
project(Mehfil CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(src third_party)

# Everything except main.cpp goes into a library so tests can link it too.
file(GLOB_RECURSE MEHFIL_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM MEHFIL_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(mehfil_core STATIC ${MEHFIL_SOURCES})
if (WIN32)
    target_link_libraries(mehfil_core PUBLIC ws2_32 crypt32)   # sockets + certificates for cpp-httplib
endif()

# OpenSSL lets cpp-httplib make HTTPS calls to the Google APIs.
# If CMake can't find it, set OPENSSL_ROOT_DIR to where OpenSSL is installed,
# e.g. cmake -S . -B build -DOPENSSL_ROOT_DIR="C:/Program Files/OpenSSL-Win64"
find_package(OpenSSL REQUIRED)
target_compile_definitions(mehfil_core PUBLIC CPPHTTPLIB_OPENSSL_SUPPORT)
target_link_libraries(mehfil_core PUBLIC OpenSSL::SSL OpenSSL::Crypto)

add_executable(mehfil src/main.cpp)
target_link_libraries(mehfil PRIVATE mehfil_core)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(mehfil_tests ${TEST_SOURCES})
target_link_libraries(mehfil_tests PRIVATE mehfil_core)
