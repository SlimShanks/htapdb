#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>

#include "pager/pager.h"

#define CHECK(cond)                                                   \
  do {                                                                \
    if (!(cond)) {                                                    \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::exit(1);                                                   \
    }                                                                 \
  } while (0)

using namespace htap;

int main() {
  const auto path = (std::filesystem::temp_directory_path() / "htap_test.db").string();
  std::filesystem::remove(path);
  PageId id = 0;

  {  // create, allocate, write
    Pager p;
    CHECK(p.Open(path).ok());
    CHECK(p.page_count() == 1);
    CHECK(p.Allocate(PageType::Data, &id).ok());
    CHECK(id == 1);
    Page pg;
    pg.Zero();
    pg.set_type(PageType::Data);
    std::memcpy(pg.payload(), "hello", 6);
    CHECK(p.Write(id, pg).ok());
    p.Close();
  }
  {  // reopen, data survived
    Pager p;
    CHECK(p.Open(path).ok());
    CHECK(p.page_count() == 2);
    Page pg;
    CHECK(p.Read(id, &pg).ok());
    CHECK(std::memcmp(pg.payload(), "hello", 6) == 0);
    p.Close();
  }
  {  // flip one byte on disk
    std::fstream f(path, std::ios::in | std::ios::out | std::ios::binary);
    f.seekp(kPageSize + 100);
    const char c = 'X';
    f.write(&c, 1);
  }
  {  // checksum must catch it
    Pager p;
    CHECK(p.Open(path).ok());
    Page pg;
    const Status s = p.Read(id, &pg);
    CHECK(!s.ok());
    CHECK(s.code() == Code::Corruption);
  }

  std::filesystem::remove(path);
  std::puts("pager tests passed");
  return 0;
}