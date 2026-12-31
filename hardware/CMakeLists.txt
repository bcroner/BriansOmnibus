find_package(verilator HINTS $ENV{VERILATOR_ROOT})
if(NOT verilator_FOUND)
    message(FATAL_ERROR "Verilator 5 not found. Install it, or configure with -DOMNIBUS_ENABLE_VERILATOR=OFF.")
endif()

set(CORE core/omnibus_rv64_cpu.sv core/omnibus_decoder.sv core/omnibus_alu.sv core/omnibus_muldiv.sv core/omnibus_mmu.sv
         core/omnibus_vector_unit.sv isa_extensions/omnibus_isa_ext.sv vector_bridge/omnibus_vector_bridge.sv)
set(BONER boner_cores/boner_core.sv boner_cores/boner_cluster.sv boner_cores/boner_dma_2sat.sv boner_cores/boner_omnibus_mmio.sv)
set(VFLAGS -O3 --x-assign unique --x-initial unique -Wno-fatal)

# The whole SoC: runs any bare-metal RV64 ELF.
add_executable(omnibus_sim sim/omnibus_sim.cpp)
target_compile_options(omnibus_sim PRIVATE -O2)
verilate(omnibus_sim PREFIX Vomnibus_soc TOP_MODULE omnibus_soc VERILATOR_ARGS ${VFLAGS}
         SOURCES soc/omnibus_soc.sv soc/omnibus_quad_cluster.sv ${CORE} ${BONER})

# Block tests
foreach(b isa_ext:isa_extensions decoder:core mmu:core vector_bridge:vector_bridge)
    string(REPLACE ":" ";" b ${b})
    list(GET b 0 n)
    list(GET b 1 dir)
    add_executable(tb_${n} sim/tb_${n}.cpp)
    target_include_directories(tb_${n} PRIVATE ${CMAKE_SOURCE_DIR}/common)
    verilate(tb_${n} PREFIX Vomnibus_${n} TOP_MODULE omnibus_${n} SOURCES ${dir}/omnibus_${n}.sv)
    add_test(NAME rtl.${n} COMMAND tb_${n})
endforeach()

set(E2E ${CMAKE_SOURCE_DIR}/tools/e2e.sh)
set(SIM $<TARGET_FILE:omnibus_sim>)
foreach(t must_fail flags tso smc smp dev)
    add_test(NAME rtl.${t} COMMAND ${E2E} bare ${SIM} t_${t})
endforeach()
foreach(seed RANGE 1 8)
    add_test(NAME rtl.vector.${seed} COMMAND ${E2E} vector ${SIM} ${seed})
endforeach()
add_test(NAME rtl.firmware COMMAND ${E2E} firmware ${SIM})
foreach(isa x86 arm)
    add_test(NAME rtl.translate.${isa} COMMAND ${E2E} rtl $<TARGET_FILE:omnibus_lift> ${SIM} ${isa} "" "-DROUNDS=4 -DNO_FP")
    add_test(NAME rtl.translate.${isa}.portable COMMAND ${E2E} rtl $<TARGET_FILE:omnibus_lift> ${SIM} ${isa} --portable "-DROUNDS=4 -DNO_FP")
endforeach()
set(RISCV_TESTS_DIR "" CACHE PATH "Checkout of riscv-software-src/riscv-tests; adds the rtl.riscv-tests test")
if(RISCV_TESTS_DIR)
    add_test(NAME rtl.riscv-tests COMMAND ${CMAKE_SOURCE_DIR}/tools/run_riscv_tests.sh ${SIM} ${RISCV_TESTS_DIR} ${CMAKE_BINARY_DIR}/riscv-tests)
endif()
get_property(all DIRECTORY PROPERTY TESTS)
set_tests_properties(${all} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 1200
    ENVIRONMENT "OMNIBUS_WORK=${CMAKE_BINARY_DIR}/e2e;OMNIBUS_REQUIRE=$<BOOL:${OMNIBUS_REQUIRE_ALL_TESTS}>")
