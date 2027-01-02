# OpenSTA: register-to-register timing of a synthesized netlist, before placement (no wires).
#   TOP=<module> PS=<clock period, ps> DIR=<work dir of synth.sh> sta -exit sta.tcl          (or openroad -exit, with LEFS="tech.lef cells.lef")
if {[info exists ::env(LEFS)]} { foreach f $::env(LEFS) { read_lef $f } }        ;# only the openroad binary needs these
read_liberty $::env(DIR)/cells.lib
if {[file exists $::env(DIR)/sram.lib]} { read_liberty $::env(DIR)/sram.lib }
read_verilog $::env(DIR)/netlist.v
link_design $::env(TOP)
set p [expr {$::env(PS) / 1000.0}]
create_clock -name clk -period $p [get_ports clk]
set_false_path -from [get_ports rst_n]
set_input_delay 0 -clock clk [all_inputs]
set_output_delay 0 -clock clk [all_outputs]
set_driving_cell -lib_cell sky130_fd_sc_hd__buf_2 [all_inputs]
set_load 0.02 [all_outputs]
set n [expr {[info exists ::env(PATHS)] ? $::env(PATHS) : 1}]
report_checks -path_delay max -group_path_count $n -fields {slew cap fanout} -format [expr {$n > 1 ? "end" : "full"}] -digits 2
report_worst_slack -max
puts "Fmax [format %.1f [expr {1000.0 / ($p - [worst_slack -max])}]] MHz (cells only, typical corner)"
