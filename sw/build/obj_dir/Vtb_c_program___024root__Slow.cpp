// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_c_program.h for the primary calling header

#include "Vtb_c_program__pch.h"
#include "Vtb_c_program__Syms.h"
#include "Vtb_c_program___024root.h"

void Vtb_c_program___024root___ctor_var_reset(Vtb_c_program___024root* vlSelf);

Vtb_c_program___024root::Vtb_c_program___024root(Vtb_c_program__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_c_program___024root___ctor_var_reset(this);
}

void Vtb_c_program___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_c_program___024root::~Vtb_c_program___024root() {
}
