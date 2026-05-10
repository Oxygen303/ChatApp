cmake_minimum_required(VERSION 3.16)

project(ClientChat VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)
find_package(QCoro6 REQUIRED COMPONENTS Core Network)

set(PROJECT_SOURCES
    client/ui/main.cpp
    client/ui/mainwindow.cpp
    client/ui/mainwindow.h
    client/ui/mainwindow.ui
    client/ui/chat.cpp
    client/ui/chat.h
    client/ui/chat.ui
    client/ui/login.cpp
    client/ui/login.h
    client/ui/login.ui
    client/ui/settings.cpp
    client/ui/settings.h
    client/ui/settings.ui
    client/network/network_manager.cpp
    client/network/network_manager.h
    client/json/message_manager.cpp
    client/json/message_manager.h
    server/server.cpp
)

qt_add_executable(ClientChat
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
)

target_link_libraries(ClientChat PRIVATE
    Qt6::Widgets
    Qt6::Network
    QCoro6::Core
    QCoro6::Network
)

target_include_directories(ClientChat PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/client/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/client/network
    ${CMAKE_CURRENT_SOURCE_DIR}/client/json
    ${CMAKE_CURRENT_SOURCE_DIR}/server
)

set_target_properties(ClientChat PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

qt_finalize_executable(ClientChat)