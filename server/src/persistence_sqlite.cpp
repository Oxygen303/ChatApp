#include "server/persistence_sqlite.hpp"

#include <stdexcept>

#if defined(CHAT_ENABLE_DB)
#include <sqlite3.h>
#endif

namespace chat::server {

struct SqlitePersistence::Impl {
#if defined(CHAT_ENABLE_DB)
  sqlite3* db{nullptr};
#endif
};

SqlitePersistence::SqlitePersistence(std::string dbPath) : dbPath_(std::move(dbPath)), impl_(std::make_unique<Impl>()) {}

SqlitePersistence::~SqlitePersistence() {
#if defined(CHAT_ENABLE_DB)
  if (impl_ && impl_->db) sqlite3_close(impl_->db);
#endif
}

void SqlitePersistence::init() {
#if defined(CHAT_ENABLE_DB)
  if (sqlite3_open(dbPath_.c_str(), &impl_->db) != SQLITE_OK) {
    throw std::runtime_error("sqlite3_open failed");
  }
  const char* ddl =
      "CREATE TABLE IF NOT EXISTS public_messages("
      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
      "sender TEXT NOT NULL,"
      "text TEXT NOT NULL,"
      "ts TEXT NOT NULL"
      ");"
      "CREATE TABLE IF NOT EXISTS private_messages("
      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
      "sender TEXT NOT NULL,"
      "target TEXT NOT NULL,"
      "text TEXT NOT NULL,"
      "ts TEXT NOT NULL"
      ");"
      "CREATE TABLE IF NOT EXISTS group_messages("
      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
      "sender TEXT NOT NULL,"
      "group_name TEXT NOT NULL,"
      "text TEXT NOT NULL,"
      "ts TEXT NOT NULL"
      ");";
  char* err = nullptr;
  if (sqlite3_exec(impl_->db, ddl, nullptr, nullptr, &err) != SQLITE_OK) {
    const std::string msg = err ? err : "sqlite3_exec failed";
    sqlite3_free(err);
    throw std::runtime_error(msg);
  }
#endif
}

namespace {
#if defined(CHAT_ENABLE_DB)
void exec_insert(sqlite3* db, const char* sql, const std::string& a, const std::string& b, const std::string& c, const std::string& d) {
  sqlite3_stmt* stmt = nullptr;
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return;
  sqlite3_bind_text(stmt, 1, a.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_bind_text(stmt, 2, b.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_bind_text(stmt, 3, c.c_str(), -1, SQLITE_TRANSIENT);
  if (!d.empty()) sqlite3_bind_text(stmt, 4, d.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_step(stmt);
  sqlite3_finalize(stmt);
}
#endif
}  // namespace

void SqlitePersistence::add_public_message(const std::string& sender, const std::string& text, const std::string& timestampIso) {
#if defined(CHAT_ENABLE_DB)
  exec_insert(impl_->db, "INSERT INTO public_messages(sender,text,ts) VALUES(?,?,?)", sender, text, timestampIso, "");
#else
  (void)sender;
  (void)text;
  (void)timestampIso;
#endif
}

void SqlitePersistence::add_private_message(
    const std::string& sender, const std::string& target, const std::string& text, const std::string& timestampIso) {
#if defined(CHAT_ENABLE_DB)
  exec_insert(impl_->db, "INSERT INTO private_messages(sender,target,text,ts) VALUES(?,?,?,?)", sender, target, text, timestampIso);
#else
  (void)sender;
  (void)target;
  (void)text;
  (void)timestampIso;
#endif
}

void SqlitePersistence::add_group_message(
    const std::string& sender, const std::string& group, const std::string& text, const std::string& timestampIso) {
#if defined(CHAT_ENABLE_DB)
  exec_insert(impl_->db, "INSERT INTO group_messages(sender,group_name,text,ts) VALUES(?,?,?,?)", sender, group, text, timestampIso);
#else
  (void)sender;
  (void)group;
  (void)text;
  (void)timestampIso;
#endif
}

}  // namespace chat::server

