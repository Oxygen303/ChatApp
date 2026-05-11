cmake_minimum_required(VERSION 3.24)

project(chat_capstone
  VERSION 0.1.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CHAT_ENABLE_TESTS "Build unit tests" ON)
option(CHAT_ENABLE_DB "Enable SQLite persistence (bonus)" ON)
option(CHAT_ENABLE_LLM "Enable LLM assistant integration (bonus)" ON)

add_library(chat_warnings INTERFACE)
target_compile_options(chat_warnings INTERFACE
  $<$<CXX_COMPILER_ID:Clang,GNU>:-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion>
  $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

add_subdirectory(shared)
add_subdirectory(server)
add_subdirectory(client)

if (CHAT_ENABLE_TESTS)
  include(CTest)
  enable_testing()
  add_subdirectory(tests)
endif()

