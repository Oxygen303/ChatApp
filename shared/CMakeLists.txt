add_library(chat_shared)

target_sources(chat_shared
  PRIVATE
    src/protocol.cpp
    src/time.cpp
)

target_include_directories(chat_shared
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(chat_shared
  PUBLIC
    chat_warnings
)

