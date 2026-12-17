#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "common/types.h"

namespace htap {

enum class PageType : std::uint16_t {
  Free = 0,
  Super = 1,
  BTreeInternal = 2,
  BTreeLeaf = 3,
  Data = 4,
};

// First 16 bytes of every page. Checksum covers bytes [8, kPageSize).
struct PageHeader {
  std::uint64_t checksum;
  PageId page_id;
  std::uint16_t type;
  std::uint16_t reserved;
};
static_assert(sizeof(PageHeader) == 16);

constexpr std::size_t kPageHeaderSize = sizeof(PageHeader);

class Page {
 public:
  static constexpr std::size_t kPayloadSize = kPageSize - kPageHeaderSize;

  void Zero() { std::memset(data_, 0, kPageSize); }

  std::byte* data() { return data_; }
  const std::byte* data() const { return data_; }

  PageHeader header() const {
    PageHeader h;
    std::memcpy(&h, data_, sizeof h);
    return h;
  }
  void set_header(const PageHeader& h) { std::memcpy(data_, &h, sizeof h); }

  PageType type() const { return static_cast<PageType>(header().type); }
  void set_type(PageType t) {
    PageHeader h = header();
    h.type = static_cast<std::uint16_t>(t);
    set_header(h);
  }

  std::byte* payload() { return data_ + kPageHeaderSize; }
  const std::byte* payload() const { return data_ + kPageHeaderSize; }

 private:
  alignas(8) std::byte data_[kPageSize]{};
};

}  // namespace htap