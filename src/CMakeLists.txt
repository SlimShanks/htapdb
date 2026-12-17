add_library(htap_common INTERFACE)
target_include_directories(htap_common INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_library(htap_io STATIC io/file.cpp)
target_link_libraries(htap_io PUBLIC htap_common)

add_library(htap_pager STATIC pager/pager.cpp)
target_link_libraries(htap_pager PUBLIC htap_io htap_common)