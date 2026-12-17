#pragma once
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <string>

#include "common/status.h"

namespace htap {

// Blocking file access. Later this becomes one implementation of an
// IoBackend interface (io_uring etc.), so keep all disk access behind it.
class File {
 public:
  File() = default;
  ~File() { Close(); }
  File(const File&) = delete;
  File& operator=(const File&) = delete;

  Status Open(const std::string& path, bool create_if_missing);
  void Close();

  Status ReadAt(std::uint64_t offset, void* buf, std::size_t len);
  Status WriteAt(std::uint64_t offset, const void* buf, std::size_t len);
  Status Size(std::uint64_t* out);
  Status Sync();  // flush only for now; real fsync needed before WAL work

 private:
  std::fstream f_;
};

}  // namespace htap