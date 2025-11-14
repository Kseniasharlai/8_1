cmake_minimum_required(VERSION 3.20)
project(8)

set(CMAKE_CXX_STANDARD 20)

# Спробуємо знайти LLVM через Homebrew
if(EXISTS "/opt/homebrew/opt/llvm")
    set(LLVM_DIR "/opt/homebrew/opt/llvm/lib/cmake/llvm")
    set(Clang_DIR "/opt/homebrew/opt/llvm/lib/cmake/clang")
    include_directories("/opt/homebrew/opt/llvm/include")
    link_directories("/opt/homebrew/opt/llvm/lib")
elseif(EXISTS "/usr/local/opt/llvm")
    set(LLVM_DIR "/usr/local/opt/llvm/lib/cmake/llvm")
    set(Clang_DIR "/usr/local/opt/llvm/lib/cmake/clang")
    include_directories("/usr/local/opt/llvm/include")
    link_directories("/usr/local/opt/llvm/lib")
endif()

# Знаходимо LLVM
find_package(LLVM REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

# Компілюємо тільки main.cpp (test.cpp - це файл для аналізу)
add_executable(8 main.cpp)

# Знаходимо libclang
find_library(CLANG_LIBRARY
        NAMES clang libclang
        HINTS
        ${LLVM_LIBRARY_DIRS}
        /opt/homebrew/opt/llvm/lib
        /usr/local/opt/llvm/lib
)

if(NOT CLANG_LIBRARY)
    message(FATAL_ERROR "libclang not found. Install with: brew install llvm")
endif()

message(STATUS "Found libclang: ${CLANG_LIBRARY}")

target_link_libraries(8 ${CLANG_LIBRARY})