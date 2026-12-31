set period [expr {$::env(CLOCK_PS) / 1000.0}]
create_clock -name clk -period $period [get_ports clk]
set others [all_inputs -no_clocks]
set_input_delay  [expr {$period * 0.1}] -clock clk $others
set_output_delay [expr {$period * 0.1}] -clock clk [all_outputs]
