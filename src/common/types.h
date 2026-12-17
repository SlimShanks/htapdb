#pragma once
#include <cstddef>
#include <cstdint>

namespace htap {

using PageId = std::uint32_t;

constexpr PageId kInvalidPage = 0xFFFFFFFFu;
constexpr std::size_t kPageSize = 4096;

}  // namespace htap