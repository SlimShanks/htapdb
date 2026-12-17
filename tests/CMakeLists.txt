add_executable(test_pager test_pager.cpp)
target_link_libraries(test_pager PRIVATE htap_pager)
add_test(NAME pager COMMAND test_pager)