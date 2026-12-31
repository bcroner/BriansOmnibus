add_library(omnibus_lifter INTERFACE)
target_include_directories(omnibus_lifter INTERFACE lifter jit_cache)
target_link_libraries(omnibus_lifter INTERFACE omnibus_common)

foreach(t omnibus_lift tests/lifter_test tests/loader_test jit_cache/jit_cache_test)
    get_filename_component(n ${t} NAME)
    add_executable(${n} ${t}.cpp)
    target_link_libraries(${n} PRIVATE omnibus_lifter)
endforeach()

add_test(NAME lifter COMMAND lifter_test)
add_test(NAME jit_cache COMMAND jit_cache_test)
add_test(NAME loader COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh loader $<TARGET_FILE:loader_test>)

# Real Windows and macOS binaries, translated, run under QEMU, compared with a native build.
foreach(isa x86 arm)
    foreach(opt O0 O1 O2 O3 Os)
        add_test(NAME translate.${isa}.${opt} COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh qemu $<TARGET_FILE:omnibus_lift> ${isa} -${opt})
    endforeach()
    add_test(NAME translate.${isa}.nofuse COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh qemu $<TARGET_FILE:omnibus_lift> ${isa} -O2 --no-fuse)
endforeach()
add_test(NAME translate.x86.sse41 COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh qemu $<TARGET_FILE:omnibus_lift> x86 "-O2 -msse4.1")
add_test(NAME translate.x86.avx2 COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh qemu $<TARGET_FILE:omnibus_lift> x86 "-O3 -mavx2 -mpopcnt")
add_test(NAME translate.arm.chained COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh qemu $<TARGET_FILE:omnibus_lift> arm -O2 "" 13.0)
add_test(NAME translate.cli COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh cli $<TARGET_FILE:omnibus_lift>)
get_property(all DIRECTORY PROPERTY TESTS)
set_tests_properties(${all} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 600
    ENVIRONMENT "OMNIBUS_WORK=${CMAKE_BINARY_DIR}/e2e;OMNIBUS_REQUIRE=$<BOOL:${OMNIBUS_REQUIRE_ALL_TESTS}>")
