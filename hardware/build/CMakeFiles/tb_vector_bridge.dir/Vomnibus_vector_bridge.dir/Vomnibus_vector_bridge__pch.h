// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Precompiled header
//
// Internal details; most user sources do not need this header,
// unless using verilator public meta comments.
// Suggest use Vomnibus_vector_bridge.h instead.

#ifndef VERILATED_VOMNIBUS_VECTOR_BRIDGE__PCH_H_
#define VERILATED_VOMNIBUS_VECTOR_BRIDGE__PCH_H_  // guard

// GCC and Clang only will precompile headers (PCH) for the first header.
// So, make sure this is the one and only PCH.
// If multiple module's includes are needed, use individual includes.
#ifdef VL_PCH_INCLUDED
# error "Including multiple precompiled header files"
#endif
#define VL_PCH_INCLUDED


#include "verilated.h"

#include "Vomnibus_vector_bridge__Syms.h"
#include "Vomnibus_vector_bridge.h"

// Additional include files added using '--compiler-include'

#endif  // guard
