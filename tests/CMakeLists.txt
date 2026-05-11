include(FetchContent)

find_package(Qt6 REQUIRED COMPONENTS Core)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
)

# Prevent overriding parent project's compiler/linker settings.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(chat_tests)

target_sources(chat_tests
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../client/include/client/inetwork_client.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../client/include/client/app_controller.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../client/src/app_controller.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../server/include/server/state.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../server/src/state.cpp
    test_protocol.cpp
    test_state.cpp
    test_controller.cpp
)

target_include_directories(chat_tests
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../server/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../client/include
)

target_link_libraries(chat_tests
  PRIVATE
    chat_shared
    chat_warnings
    gtest_main
    gmock
    Qt6::Core
)

set_target_properties(chat_tests PROPERTIES AUTOMOC ON)

add_test(NAME chat_tests COMMAND chat_tests)

