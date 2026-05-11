add_executable(chat_server)

target_sources(chat_server
  PRIVATE
    src/main.cpp
    src/chat_server.cpp
    src/session.cpp
    src/state.cpp
    src/router.cpp
    src/persistence_sqlite.cpp
)

target_include_directories(chat_server
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Boost.Asio uses Boost.System error_code; many environments ship Boost headers
# but not a separate boost_system CMake package. We force header-only Boost.System.
target_compile_definitions(chat_server PRIVATE
  BOOST_ERROR_CODE_HEADER_ONLY=1
  BOOST_SYSTEM_NO_LIB=1
)

target_link_libraries(chat_server
  PRIVATE
    chat_shared
    chat_warnings
)

if (CHAT_ENABLE_DB)
  find_package(SQLite3)
  if (SQLite3_FOUND)
    target_compile_definitions(chat_server PRIVATE CHAT_ENABLE_DB=1)
    target_link_libraries(chat_server PRIVATE SQLite3::SQLite3)
  else()
    message(WARNING "SQLite3 not found; building without DB bonus.")
  endif()
endif()

