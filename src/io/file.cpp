#include "io/file.h"

namespace htap {

Status File::Open(const std::string& path, bool create_if_missing) {
  Close();
  const auto mode = std::ios::in | std::ios::out | std::ios::binary;
  f_.open(path, mode);
  if (!f_.is_open() && create_if_missing) {
    f_.clear();
    std::ofstream create(path, std::ios::binary);  // creates empty file
    create.close();
    f_.open(path, mode);
  }
  if (!f_.is_open()) return Status::IoError("cannot open file: " + path);
  return Status::Ok();
}

void File::Close() {
  if (f_.is_open()) f_.close();
  f_.clear();
}

Status File::ReadAt(std::uint64_t offset, void* buf, std::size_t len) {
  f_.clear();
  f_.seekg(static_cast<std::streamoff>(offset));
  f_.read(static_cast<char*>(buf), static_cast<std::streamsize>(len));
  if (static_cast<std::size_t>(f_.gcount()) != len) {
    f_.clear();
    return Status::IoError("short read");
  }
  return Status::Ok();
}

Status File::WriteAt(std::uint64_t offset, const void* buf, std::size_t len) {
  f_.clear();
  f_.seekp(static_cast<std::streamoff>(offset));
  f_.write(static_cast<const char*>(buf), static_cast<std::streamsize>(len));
  if (!f_) {
    f_.clear();
    return Status::IoError("write failed");
  }
  return Status::Ok();
}

Status File::Size(std::uint64_t* out) {
  f_.clear();
  f_.seekg(0, std::ios::end);
  const auto pos = f_.tellg();
  if (pos < 0) return Status::IoError("cannot get file size");
  *out = static_cast<std::uint64_t>(pos);
  return Status::Ok();
}

Status File::Sync() {
  f_.flush();
  return f_ ? Status::Ok() : Status::IoError("flush failed");
}

}  // namespace htap