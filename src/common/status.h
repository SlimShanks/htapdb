#pragma once
#include <string>
#include <utility>

namespace htap {

enum class Code { Ok, IoError, Corruption, InvalidArgument, NotFound };

class Status {
 public:
  Status() = default;

  static Status Ok() { return Status(); }
  static Status IoError(std::string m) { return Status(Code::IoError, std::move(m)); }
  static Status Corruption(std::string m) { return Status(Code::Corruption, std::move(m)); }
  static Status InvalidArgument(std::string m) { return Status(Code::InvalidArgument, std::move(m)); }
  static Status NotFound(std::string m) { return Status(Code::NotFound, std::move(m)); }

  bool ok() const { return code_ == Code::Ok; }
  Code code() const { return code_; }
  const std::string& message() const { return msg_; }

 private:
  Status(Code c, std::string m) : code_(c), msg_(std::move(m)) {}

  Code code_ = Code::Ok;
  std::string msg_;
};

}  // namespace htap