#pragma once
#include <cstddef>
#include <cstdint>

namespace htap {

// Placeholder: FNV-1a 64-bit. Swap for XXH3 later; only this function changes.
inline std::uint64_t Checksum64(const void* data, std::size_t len) {
  const auto* p = static_cast<const unsigned char*>(data);
  std::uint64_t h = 1469598103934665603ULL;
  for (std::size_t i = 0; i < len; ++i) {
    h ^= p[i];
    h *= 1099511628211ULL;
  }
  return h;
}

}  // namespace htap