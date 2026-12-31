# OpenROAD-flow-scripts design: placement, clock tree and routing of a netlist from synth.sh.
#   DESIGN_NAME, NETLIST and CLOCK_PS come from the environment (see .github/workflows/gds_tapeout.yml)
export PLATFORM            = sky130hd
export DESIGN_NICKNAME     = $(DESIGN_NAME)
export VERILOG_FILES       = $(NETLIST)
export SYNTH_NETLIST_FILES = $(NETLIST)
export SDC_FILE            = $(dir $(DESIGN_CONFIG))constraint.sdc
export CORE_UTILIZATION   ?= 45
export PLACE_DENSITY_LB_ADDON ?= 0.15
export TNS_END_PERCENT    ?= 50
