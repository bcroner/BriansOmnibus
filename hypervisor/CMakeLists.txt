add_library(omnibus_hypervisor INTERFACE)
target_include_directories(omnibus_hypervisor INTERFACE . compositor apple_smc edk2_riscv)
target_link_libraries(omnibus_hypervisor INTERFACE omnibus_common omnibus_lifter)

foreach(t omnibusd omnibus_tui)
    add_executable(${t} ${t}.cpp)
    target_link_libraries(${t} PRIVATE omnibus_hypervisor)
endforeach()

foreach(t kvm_runner_test linux_kvm_test launcher_test compositor/tab_switcher_test compositor/hotkey_daemon_test
          compositor/drm_backend_test apple_smc/applesmc_test edk2_riscv/igdc_snapshot_test edk2_riscv/opensbi_platform_test)
    get_filename_component(n ${t} NAME)
    add_executable(${n} ${t}.cpp)
    target_link_libraries(${n} PRIVATE omnibus_hypervisor)
    string(REPLACE "_test" "" short ${n})
    add_test(NAME ${short} COMMAND ${n})
endforeach()
target_sources(opensbi_platform_test PRIVATE edk2_riscv/opensbi_platform.c)
set_tests_properties(linux_kvm PROPERTIES SKIP_RETURN_CODE 77)
add_test(NAME tui COMMAND omnibus_tui --snapshot-frame)
add_test(NAME daemon COMMAND omnibusd --status)
add_test(NAME firmware.qemu COMMAND ${CMAKE_SOURCE_DIR}/tools/e2e.sh firmware)
set_tests_properties(firmware.qemu PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 120
    ENVIRONMENT "OMNIBUS_WORK=${CMAKE_BINARY_DIR}/e2e;OMNIBUS_REQUIRE=$<BOOL:${OMNIBUS_REQUIRE_ALL_TESTS}>")
