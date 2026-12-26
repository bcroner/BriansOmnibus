add_library(omnibus_lifter INTERFACE)
target_include_directories(omnibus_lifter INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/lifter
    ${CMAKE_CURRENT_SOURCE_DIR}/jit_cache
)

add_executable(omnibus_lift omnibus_lift.cpp)
target_link_libraries(omnibus_lift PRIVATE omnibus_lifter)

add_executable(lifter_test lifter/lifter_test.cpp)
target_link_libraries(lifter_test PRIVATE omnibus_lifter)

add_executable(vector_lifter_test lifter/vector_lifter_test.cpp)
target_link_libraries(vector_lifter_test PRIVATE omnibus_lifter)

add_executable(binary_loader_test lifter/binary_loader_test.cpp)
target_link_libraries(binary_loader_test PRIVATE omnibus_lifter)

add_executable(jit_cache_test jit_cache/jit_cache_test.cpp)
target_link_libraries(jit_cache_test PRIVATE omnibus_lifter)
