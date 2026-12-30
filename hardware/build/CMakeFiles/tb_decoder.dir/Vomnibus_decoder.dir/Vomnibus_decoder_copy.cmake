# Verilated -*- CMake -*-
# DESCRIPTION: Verilator output: CMake include script with class lists
#
# This CMake script lists generated Verilated files, for including in higher level CMake scripts.
# This file is meant to be consumed by the verilate() function,
# which becomes available after executing `find_package(verilator).

### Constants...
set(PERL "perl" CACHE FILEPATH "Perl executable (from $PERL, defaults to 'perl' if not set)")
set(PYTHON3 "python3" CACHE FILEPATH "Python3 executable (from $PYTHON3, defaults to 'python3' if not set)")
set(VERILATOR_ROOT "/opt/homebrew/share/verilator" CACHE PATH "Path to Verilator kit (from $VERILATOR_ROOT)")
set(VERILATOR_SOLVER "" CACHE STRING "Default SMT solver for constrained randomization (from $VERILATOR_SOLVER)")

### Compiler flags...
# User CFLAGS (from -CFLAGS on Verilator command line)
set(Vomnibus_decoder_USER_CFLAGS )
# User LDLIBS (from -LDFLAGS on Verilator command line)
set(Vomnibus_decoder_USER_LDLIBS )

### Switches...
# SystemC output mode?  0/1 (from --sc)
set(Vomnibus_decoder_SC 0)
# Coverage output mode?  0/1 (from --coverage)
set(Vomnibus_decoder_COVERAGE 0)
# DPI generated?  0/1
set(Vomnibus_decoder_DPI 0)
# Timing mode?  0/1
set(Vomnibus_decoder_TIMING 0)
# Threaded output mode?  1/N threads (from --threads)
set(Vomnibus_decoder_THREADS 1)
# FST Tracing output mode? 0/1 (from --trace-fst)
set(Vomnibus_decoder_TRACE_FST 0)

# SAIF Tracing output mode? 0/1 (from --trace-saif)
set(Vomnibus_decoder_TRACE_SAIF 0)

# VCD Tracing output mode?  0/1 (from --trace-vcd)
set(Vomnibus_decoder_TRACE_VCD 0)
### Sources...
# Global classes, need linked once per executable
set(Vomnibus_decoder_GLOBAL /opt/homebrew/share/verilator/include/verilated.cpp /opt/homebrew/share/verilator/include/verilated_threads.cpp)
# Generated module classes, non-fast-path, compile with low/medium optimization
set(Vomnibus_decoder_CLASSES_SLOW /Users/briancroner/Documents/GitHub/BriansOmnibus/hardware/build/CMakeFiles/tb_decoder.dir/Vomnibus_decoder.dir/Vomnibus_decoder___024root__Slow.cpp /Users/briancroner/Documents/GitHub/BriansOmnibus/hardware/build/CMakeFiles/tb_decoder.dir/Vomnibus_decoder.dir/Vomnibus_decoder___024root__0__Slow.cpp)
# Generated module classes, fast-path, compile with highest optimization
set(Vomnibus_decoder_CLASSES_FAST /Users/briancroner/Documents/GitHub/BriansOmnibus/hardware/build/CMakeFiles/tb_decoder.dir/Vomnibus_decoder.dir/Vomnibus_decoder.cpp /Users/briancroner/Documents/GitHub/BriansOmnibus/hardware/build/CMakeFiles/tb_decoder.dir/Vomnibus_decoder.dir/Vomnibus_decoder___024root__0.cpp)
# Generated support classes, non-fast-path, compile with low/medium optimization
set(Vomnibus_decoder_SUPPORT_SLOW /Users/briancroner/Documents/GitHub/BriansOmnibus/hardware/build/CMakeFiles/tb_decoder.dir/Vomnibus_decoder.dir/Vomnibus_decoder__Syms__Slow.cpp)
# Generated support classes, fast-path, compile with highest optimization
set(Vomnibus_decoder_SUPPORT_FAST )
# All dependencies
set(Vomnibus_decoder_DEPS /opt/homebrew/Cellar/verilator/5.054/bin/verilator_bin /opt/homebrew/share/verilator/include/verilated_std.sv /opt/homebrew/share/verilator/include/verilated_std_waiver.vlt /Users/briancroner/Documents/GitHub/BriansOmnibus/hardware/core/omnibus_decoder.sv)
# User .cpp files (from .cpp's on Verilator command line)
set(Vomnibus_decoder_USER_CLASSES )
