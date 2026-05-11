#pragma once

#include "server/state.hpp"

#include <memory>
#include <string>

namespace chat::server {

class SqlitePersistence final : public Persistence {
 public:
  explicit SqlitePersistence(std::string dbPath);
  ~SqlitePersistence() override;

  void init() override;
  void add_public_message(const std::string& sender, const std::string& text, const std::string& timestampIso) override;
  void add_private_message(const std::string& sender, const std::string& target, const std::string& text, const std::string& timestampIso) override;
  void add_group_message(const std::string& sender, const std::string& group, const std::string& text, const std::string& timestampIso) override;

 private:
  std::string dbPath_;
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace chat::server

