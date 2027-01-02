find_package(verilator HINTS $ENV{VERILATOR_ROOT})
if(NOT verilator_FOUND)
    message(FATAL_ERROR "Verilator 5 not found. Install it, or configure with -DOMNIBUS_ENABLE_VERILATOR=OFF.")
endif()

set(CORE core/omnibus_rv64_cpu.sv core/omnibus_decoder.sv core/omnibus_alu.sv core/omnibus_muldiv.sv core/omnibus_mmu.sv core/omnibus_fpu.sv
         core/omnibus_sv39.sv core/omnibus_utlb.sv core/omnibus_l1.sv core/omnibus_sram.sv core/omnibus_regfile.sv core/omnibus_pmp.sv core/omnibus_rvc.sv
         core/omnibus_vector_unit.sv isa_extensions/omnibus_isa_ext.sv vector_bridge/omnibus_vector_bridge.sv)
set(BONER boner_cores/boner_core.sv boner_cores/boner_cluster.sv boner_cores/boner_dma_2sat.sv boner_cores/boner_omnibus_mmio.sv)
set(SOC soc/omnibus_soc.sv soc/omnibus_quad_cluster.sv soc/omnibus_plic.sv soc/omnibus_uart.sv)
set(VFLAGS -O3 --x-assign unique --x-initial unique -Wno-fatal)

# The whole SoC: runs any bare-metal RV64 ELF.
add_executable(omnibus_sim sim/omnibus_sim.cpp)
target_compile_options(omnibus_sim PRIVATE -O2)
verilate(omnibus_sim PREFIX Vomnibus_soc TOP_MODULE omnibus_soc VERILATOR_ARGS ${VFLAGS}
         SOURCES ${SOC} ${CORE} ${BONER})

# The same SoC with one hart, about three times faster to simulate: for booting Linux.
add_executable(omnibus_sim1 sim/omnibus_sim.cpp)
target_compile_options(omnibus_sim1 PRIVATE -O2)
verilate(omnibus_sim1 PREFIX Vomnibus_soc TOP_MODULE omnibus_soc VERILATOR_ARGS ${VFLAGS} -GHARTS=1
         SOURCES ${SOC} ${CORE} ${BONER})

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

add_executable(tb_fpu sim/tb_fpu.cpp)
target_include_directories(tb_fpu PRIVATE ${CMAKE_SOURCE_DIR}/common)
target_compile_options(tb_fpu PRIVATE -frounding-math)
verilate(tb_fpu PREFIX Vomnibus_fpu TOP_MODULE omnibus_fpu VERILATOR_ARGS ${VFLAGS} SOURCES core/omnibus_fpu.sv)
add_test(NAME rtl.fpu_pipeline COMMAND tb_fpu)

set(E2E ${CMAKE_SOURCE_DIR}/tools/e2e.sh)
set(SIM $<TARGET_FILE:omnibus_sim>)
foreach(t must_fail flags tso smc smp dev fpu priv)
    add_test(NAME rtl.${t} COMMAND ${E2E} bare ${SIM} t_${t})
endforeach()
foreach(seed RANGE 1 8)
    add_test(NAME rtl.vector.${seed} COMMAND ${E2E} vector ${SIM} ${seed})
endforeach()
foreach(seed RANGE 1 3)
    add_test(NAME rtl.float.${seed} COMMAND ${E2E} float ${SIM} ${seed})
endforeach()
add_test(NAME rtl.firmware COMMAND ${E2E} firmware ${SIM})
foreach(isa x86 arm)
    add_test(NAME rtl.translate.${isa} COMMAND ${E2E} rtl $<TARGET_FILE:omnibus_lift> ${SIM} ${isa} "" "-DROUNDS=4")
    add_test(NAME rtl.translate.${isa}.portable COMMAND ${E2E} rtl $<TARGET_FILE:omnibus_lift> ${SIM} ${isa} --portable "-DROUNDS=4")
endforeach()
set(RISCV_TESTS_DIR "" CACHE PATH "Checkout of riscv-software-src/riscv-tests; adds the rtl.riscv-tests test")
if(RISCV_TESTS_DIR)
    add_test(NAME rtl.riscv-tests COMMAND ${CMAKE_SOURCE_DIR}/tools/run_riscv_tests.sh ${SIM} ${RISCV_TESTS_DIR} ${CMAKE_BINARY_DIR}/riscv-tests)
endif()
get_property(all DIRECTORY PROPERTY TESTS)
set_tests_properties(${all} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 1200
    ENVIRONMENT "OMNIBUS_WORK=${CMAKE_BINARY_DIR}/e2e;OMNIBUS_REQUIRE=$<BOOL:${OMNIBUS_REQUIRE_ALL_TESTS}>")
