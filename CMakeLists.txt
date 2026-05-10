cmake_minimum_required(VERSION 3.22)
project(CS_Lab_Project VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

set(PROJECT_SOURCES
    client/ui/chat.cpp
    client/ui/login.cpp
    client/ui/main.cpp
    client/ui/mainwindow.cpp
    client/ui/settings.cpp
    client/network/network_manager.cpp
    client/json/message_manager.cpp
    client/ui/chat.h
    client/ui/login.h
    client/ui/mainwindow.h
    client/ui/settings.h
    client/network/network_manager.h
    client/json/message_manager.h
    client/ui/chat.ui
    client/ui/login.ui
    client/ui/mainwindow.ui
    client/ui/settings.ui
)

qt_add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        client/ui
        client/network
        client/json
)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)
