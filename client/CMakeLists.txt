add_executable(chat_client)

target_sources(chat_client
  PRIVATE
    include/client/inetwork_client.hpp
    include/client/app_controller.hpp
    include/client/network/qt_network_client.hpp
    include/client/ui/login_view.hpp
    include/client/ui/chat_view.hpp
    include/client/ui/settings_view.hpp
    include/client/ui/main_window.hpp
    src/main.cpp
    src/app_controller.cpp
    src/network/qt_network_client.cpp
    src/ui/login_view.cpp
    src/ui/chat_view.cpp
    src/ui/settings_view.cpp
    src/ui/main_window.cpp
)

target_include_directories(chat_client
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

target_link_libraries(chat_client
  PRIVATE
    chat_shared
    chat_warnings
    Qt6::Widgets
    Qt6::Network
)

set_target_properties(chat_client PROPERTIES AUTOMOC ON)

if (CHAT_ENABLE_LLM)
  target_compile_definitions(chat_client PRIVATE CHAT_ENABLE_LLM=1)
endif()

