add_library(omnibus_hypervisor INTERFACE)
target_include_directories(omnibus_hypervisor INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/compositor
    ${CMAKE_CURRENT_SOURCE_DIR}/apple_smc
)
add_executable(tab_switcher_test compositor/tab_switcher_test.cpp)
target_link_libraries(tab_switcher_test PRIVATE omnibus_hypervisor)
target_compile_features(tab_switcher_test PRIVATE cxx_std_20)
add_executable(applesmc_test apple_smc/applesmc_test.cpp)
target_link_libraries(applesmc_test PRIVATE omnibus_hypervisor)
target_compile_features(applesmc_test PRIVATE cxx_std_20)
