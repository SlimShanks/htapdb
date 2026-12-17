#pragma once
#include <string>

#include "common/status.h"
#include "common/types.h"
#include "io/file.h"
#include "pager/page.h"

namespace htap {

// Page 0 is the superblock. Pages are fixed 4 KB, addressed by PageId.
class Pager {
 public:
  Status Open(const std::string& path);
  void Close() { file_.Close(); }

  Status Allocate(PageType type, PageId* out);
  Status Read(PageId id, Page* out);
  Status Write(PageId id, Page& page);  // stamps page_id + checksum

  PageId page_count() const { return page_count_; }

 private:
  File file_;
  PageId page_count_ = 0;
};

}  // namespace htap