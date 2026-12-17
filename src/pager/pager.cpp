#include "pager/pager.h"

#include <cstring>

#include "common/checksum.h"

namespace htap {

namespace {
constexpr char kMagic[8] = {'H', 'T', 'A', 'P', 'D', 'B', '0', '1'};
}

Status Pager::Open(const std::string& path) {
  Status s = file_.Open(path, /*create_if_missing=*/true);
  if (!s.ok()) return s;

  std::uint64_t size = 0;
  s = file_.Size(&size);
  if (!s.ok()) return s;

  if (size == 0) {  // brand-new file: write the superblock
    Page sb;
    sb.Zero();
    sb.set_type(PageType::Super);
    std::memcpy(sb.payload(), kMagic, sizeof kMagic);
    const std::uint32_t ps = static_cast<std::uint32_t>(kPageSize);
    std::memcpy(sb.payload() + sizeof kMagic, &ps, sizeof ps);
    s = Write(0, sb);
    if (!s.ok()) return s;
    page_count_ = 1;
    return file_.Sync();
  }

  if (size % kPageSize != 0) return Status::Corruption("file size is not a multiple of page size");
  page_count_ = static_cast<PageId>(size / kPageSize);

  Page sb;
  s = Read(0, &sb);
  if (!s.ok()) return s;
  if (sb.type() != PageType::Super || std::memcmp(sb.payload(), kMagic, sizeof kMagic) != 0)
    return Status::Corruption("bad superblock magic");
  return Status::Ok();
}

Status Pager::Allocate(PageType type, PageId* out) {
  const PageId id = page_count_;
  Page p;
  p.Zero();
  p.set_type(type);
  Status s = Write(id, p);
  if (!s.ok()) return s;
  page_count_++;
  *out = id;
  return Status::Ok();
}

Status Pager::Read(PageId id, Page* out) {
  if (id >= page_count_) return Status::InvalidArgument("page id out of range");
  Status s = file_.ReadAt(static_cast<std::uint64_t>(id) * kPageSize, out->data(), kPageSize);
  if (!s.ok()) return s;

  const PageHeader h = out->header();
  if (h.page_id != id) return Status::Corruption("page id mismatch");
  if (h.checksum != Checksum64(out->data() + 8, kPageSize - 8))
    return Status::Corruption("checksum mismatch");
  return Status::Ok();
}

Status Pager::Write(PageId id, Page& page) {
  PageHeader h = page.header();
  h.page_id = id;
  h.checksum = 0;
  page.set_header(h);
  h.checksum = Checksum64(page.data() + 8, kPageSize - 8);
  page.set_header(h);
  return file_.WriteAt(static_cast<std::uint64_t>(id) * kPageSize, page.data(), kPageSize);
}

}  // namespace htap