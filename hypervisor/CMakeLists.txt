add_library(omnibus_hypervisor INTERFACE)
target_include_directories(omnibus_hypervisor INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/compositor
    ${CMAKE_CURRENT_SOURCE_DIR}/apple_smc
    ${CMAKE_CURRENT_SOURCE_DIR}/edk2_riscv
)

add_executable(omnibusd omnibusd.cpp)
target_link_libraries(omnibusd PRIVATE omnibus_hypervisor omnibus_lifter)

add_executable(omnibus_tui omnibus_tui.cpp)
target_link_libraries(omnibus_tui PRIVATE omnibus_hypervisor omnibus_lifter)

add_executable(kvm_runner_test kvm_runner_test.cpp)
target_link_libraries(kvm_runner_test PRIVATE omnibus_hypervisor omnibus_lifter)

add_executable(linux_kvm_test linux_kvm_test.cpp)
target_link_libraries(linux_kvm_test PRIVATE omnibus_hypervisor omnibus_lifter)

add_executable(tab_switcher_test compositor/tab_switcher_test.cpp)
target_link_libraries(tab_switcher_test PRIVATE omnibus_hypervisor)
add_executable(hotkey_daemon_test compositor/hotkey_daemon_test.cpp)
target_link_libraries(hotkey_daemon_test PRIVATE omnibus_hypervisor)
add_executable(drm_backend_test compositor/drm_backend_test.cpp)
target_link_libraries(drm_backend_test PRIVATE omnibus_hypervisor)
add_executable(applesmc_test apple_smc/applesmc_test.cpp)
target_link_libraries(applesmc_test PRIVATE omnibus_hypervisor)
add_executable(igdc_snapshot_test edk2_riscv/igdc_snapshot_test.cpp)
target_link_libraries(igdc_snapshot_test PRIVATE omnibus_hypervisor)

add_executable(opensbi_platform_test edk2_riscv/opensbi_platform_test.cpp edk2_riscv/opensbi_platform.c)
target_link_libraries(opensbi_platform_test PRIVATE omnibus_hypervisor)
