find_package(GTest REQUIRED)

find_package(Qt6 REQUIRED COMPONENTS Core Network)
find_package(Boost REQUIRED)

add_executable(RunServerTests 
    server_tests.cpp 
    ../server/server_logic.cpp
)

target_link_libraries(RunServerTests PRIVATE 
    GTest::gtest 
    GTest::gtest_main 
    GTest::gmock
    Boost::boost
)

add_executable(RunClientTests 
    client_tests.cpp 
    ../client/json/message_manager.cpp
)

target_link_libraries(RunClientTests PRIVATE 
    Qt6::Core 
    Qt6::Network 
    GTest::gtest 
    GTest::gtest_main 
    GTest::gmock
)

include(GoogleTest)
gtest_discover_tests(RunServerTests)
gtest_discover_tests(RunClientTests)
