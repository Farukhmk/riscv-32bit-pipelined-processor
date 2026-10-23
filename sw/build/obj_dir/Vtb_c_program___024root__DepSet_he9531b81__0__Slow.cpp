// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_c_program.h for the primary calling header

#include "Vtb_c_program__pch.h"
#include "Vtb_c_program___024root.h"

VL_ATTR_COLD void Vtb_c_program___024root___eval_static__TOP(Vtb_c_program___024root* vlSelf);

VL_ATTR_COLD void Vtb_c_program___024root___eval_static(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_static\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_c_program___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_c_program___024root___eval_static__TOP(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_static__TOP\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_c_program__DOT__delay_ms = 0U;
    vlSelfRef.tb_c_program__DOT__clk = 0U;
    vlSelfRef.tb_c_program__DOT__rst_n = 0U;
    vlSelfRef.tb_c_program__DOT__cycles = 0ULL;
    vlSelfRef.tb_c_program__DOT__retired = 0ULL;
    vlSelfRef.tb_c_program__DOT__lu_stalls = 0ULL;
    vlSelfRef.tb_c_program__DOT__taken = 0ULL;
    vlSelfRef.tb_c_program__DOT__loads = 0ULL;
    vlSelfRef.tb_c_program__DOT__stores = 0ULL;
    vlSelfRef.tb_c_program__DOT__v_id = 0U;
    vlSelfRef.tb_c_program__DOT__v_ex = 0U;
    vlSelfRef.tb_c_program__DOT__v_mem = 0U;
    vlSelfRef.tb_c_program__DOT__v_wb = 0U;
}

VL_ATTR_COLD void Vtb_c_program___024root___eval_initial__TOP(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_initial__TOP\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i;
    tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i = 0;
    VlWide<3>/*95:0*/ __Vtemp_1;
    // Body
    __Vtemp_1[0U] = 0x733d2564U;
    __Vtemp_1[1U] = 0x61795f6dU;
    __Vtemp_1[2U] = 0x64656cU;
    if ((! VL_VALUEPLUSARGS_INI(32, VL_CVT_PACK_STR_NW(3, __Vtemp_1), 
                                vlSelfRef.tb_c_program__DOT__delay_ms))) {
        vlSelfRef.tb_c_program__DOT__delay_ms = 0U;
    }
    tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTS_III(32, 0x1000U, tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i)) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_imem__DOT__mem[(0xfffU 
                                                                 & tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i)] = 0x13U;
        tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i 
            = ((IData)(1U) + tb_c_program__DOT__dut__DOT__u_imem__DOT__unnamedblk1__DOT__i);
    }
    VL_READMEM_N(true, 32, 4096, 0, std::string{"program.hex"}
                 ,  &(vlSelfRef.tb_c_program__DOT__dut__DOT__u_imem__DOT__mem)
                 , 0, ~0ULL);
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[1U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[2U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[3U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[4U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[5U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[6U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[7U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[8U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[9U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0xaU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0xbU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0xcU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0xdU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0xeU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0xfU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x10U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x11U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x12U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x13U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x14U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x15U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x16U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x17U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x18U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x19U] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x1aU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x1bU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x1cU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x1dU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x1eU] = 0U;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[0x1fU] = 0U;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i = 0U;
    while (VL_GTS_III(32, 0x1000U, tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i)) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem[(0xfffU 
                                                                                & tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i)] = 0U;
        tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i 
            = ((IData)(1U) + tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__unnamedblk3__DOT__i);
    }
    VL_READMEM_N(true, 8, 4096, 0, std::string{"data_b0.hex"}
                 ,  &(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem)
                 , 0, ~0ULL);
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i = 0U;
    while (VL_GTS_III(32, 0x1000U, tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i)) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem[(0xfffU 
                                                                                & tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i)] = 0U;
        tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i 
            = ((IData)(1U) + tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__unnamedblk3__DOT__i);
    }
    VL_READMEM_N(true, 8, 4096, 0, std::string{"data_b1.hex"}
                 ,  &(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem)
                 , 0, ~0ULL);
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i = 0U;
    while (VL_GTS_III(32, 0x1000U, tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i)) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem[(0xfffU 
                                                                                & tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i)] = 0U;
        tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i 
            = ((IData)(1U) + tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__unnamedblk3__DOT__i);
    }
    VL_READMEM_N(true, 8, 4096, 0, std::string{"data_b2.hex"}
                 ,  &(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem)
                 , 0, ~0ULL);
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i = 0U;
    while (VL_GTS_III(32, 0x1000U, tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i)) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem[(0xfffU 
                                                                                & tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i)] = 0U;
        tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i 
            = ((IData)(1U) + tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__unnamedblk3__DOT__i);
    }
    VL_READMEM_N(true, 8, 4096, 0, std::string{"data_b3.hex"}
                 ,  &(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem)
                 , 0, ~0ULL);
}

VL_ATTR_COLD void Vtb_c_program___024root___eval_final(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_final\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_c_program___024root___dump_triggers__stl(Vtb_c_program___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_c_program___024root___eval_phase__stl(Vtb_c_program___024root* vlSelf);

VL_ATTR_COLD void Vtb_c_program___024root___eval_settle(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_settle\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vtb_c_program___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb_c_program.sv", 4, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_c_program___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_c_program___024root___dump_triggers__stl(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___dump_triggers__stl\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VstlTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_c_program___024root___stl_sequent__TOP__0(Vtb_c_program___024root* vlSelf);

VL_ATTR_COLD void Vtb_c_program___024root___eval_stl(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_stl\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_c_program___024root___stl_sequent__TOP__0(vlSelf);
    }
}

extern const VlUnpacked<CData/*0:0*/, 128> Vtb_c_program__ConstPool__TABLE_haef35db4_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vtb_c_program__ConstPool__TABLE_h73e45ba6_0;
extern const VlUnpacked<CData/*1:0*/, 128> Vtb_c_program__ConstPool__TABLE_h5c4cc0af_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vtb_c_program__ConstPool__TABLE_h675ff796_0;
extern const VlUnpacked<CData/*1:0*/, 128> Vtb_c_program__ConstPool__TABLE_h81d70658_0;
extern const VlUnpacked<CData/*2:0*/, 128> Vtb_c_program__ConstPool__TABLE_h42ded2fd_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vtb_c_program__ConstPool__TABLE_hff6fb0c7_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vtb_c_program__ConstPool__TABLE_h380a7dc1_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vtb_c_program__ConstPool__TABLE_ha12b071a_0;
extern const VlUnpacked<CData/*1:0*/, 128> Vtb_c_program__ConstPool__TABLE_h5610fbfc_0;
extern const VlUnpacked<CData/*0:0*/, 32> Vtb_c_program__ConstPool__TABLE_h12e66f01_0;

VL_ATTR_COLD void Vtb_c_program___024root___stl_sequent__TOP__0(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___stl_sequent__TOP__0\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_target_ex;
    tb_c_program__DOT__dut__DOT__pc_target_ex = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__instr_id;
    tb_c_program__DOT__dut__DOT__instr_id = 0;
    CData/*2:0*/ tb_c_program__DOT__dut__DOT__imm_src_id;
    tb_c_program__DOT__dut__DOT__imm_src_id = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_a_ex;
    tb_c_program__DOT__dut__DOT__alu_a_ex = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_b_ex;
    tb_c_program__DOT__dut__DOT__alu_b_ex = 0;
    CData/*1:0*/ tb_c_program__DOT__dut__DOT__forward_a;
    tb_c_program__DOT__dut__DOT__forward_a = 0;
    CData/*1:0*/ tb_c_program__DOT__dut__DOT__forward_b;
    tb_c_program__DOT__dut__DOT__forward_b = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__rd1_fwd;
    tb_c_program__DOT__dut__DOT__rd1_fwd = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__mem_rdata_mem;
    tb_c_program__DOT__dut__DOT__mem_rdata_mem = 0;
    CData/*0:0*/ tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we;
    tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we = 0;
    CData/*0:0*/ tb_c_program__DOT__dut__DOT__u_bju__DOT__taken;
    tb_c_program__DOT__dut__DOT__u_bju__DOT__taken = 0;
    CData/*1:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0 = 0;
    SData/*15:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0 = 0;
    CData/*6:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    CData/*4:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    // Body
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr[0U] 
        = (0xfffU & (VL_LTS_III(32, 0U, (3U & vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem))
                      ? ((IData)(1U) + (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                        >> 2U)) : (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                                   >> 2U)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr[1U] 
        = (0xfffU & (VL_LTS_III(32, 1U, (3U & vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem))
                      ? ((IData)(1U) + (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                        >> 2U)) : (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                                   >> 2U)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr[2U] 
        = (0xfffU & (VL_LTS_III(32, 2U, (3U & vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem))
                      ? ((IData)(1U) + (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                        >> 2U)) : (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                                   >> 2U)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr[3U] 
        = (0xfffU & (VL_LTS_III(32, 3U, (3U & vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem))
                      ? ((IData)(1U) + (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                        >> 2U)) : (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                                                   >> 2U)));
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id 
            = (7U & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
                     >> 0xcU));
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct7_id 
            = (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
               >> 0x19U);
        tb_c_program__DOT__dut__DOT__instr_id = vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id 
            = (0x1fU & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
                        >> 0xfU));
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id 
            = (0x1fU & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
                        >> 0x14U));
        vlSelfRef.tb_c_program__DOT__dut__DOT__opcode_id 
            = (0x7fU & vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if);
    } else {
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct7_id = 0U;
        tb_c_program__DOT__dut__DOT__instr_id = 0x13U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__opcode_id = 0x13U;
    }
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en 
        = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_wb) 
           & (0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb)));
    tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we 
        = ((0xfffffffU != (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                           >> 4U)) & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem));
    tb_c_program__DOT__dut__DOT__forward_b = ((((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_mem) 
                                                & (0U 
                                                   != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem))) 
                                               & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem) 
                                                  == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_ex)))
                                               ? 1U
                                               : ((
                                                   ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_wb) 
                                                    & (0U 
                                                       != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb))) 
                                                   & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb) 
                                                      == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_ex)))
                                                   ? 2U
                                                   : 0U));
    tb_c_program__DOT__dut__DOT__forward_a = ((((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_mem) 
                                                & (0U 
                                                   != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem))) 
                                               & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem) 
                                                  == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_ex)))
                                               ? 1U
                                               : ((
                                                   ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_wb) 
                                                    & (0U 
                                                       != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb))) 
                                                   & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb) 
                                                      == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_ex)))
                                                   ? 2U
                                                   : 0U));
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0 
        = ((vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
            [(3U & ((IData)(1U) + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
            << 8U) | vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
           [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r]);
    vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall 
        = ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_ex)) 
           & ((0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex)) 
              & (((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex) 
                  == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id)) 
                 | ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex) 
                    == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id)))));
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k 
        = (3U & (- vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd[0U] 
        = (0xffU & (vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem 
                    >> (0x1fU & VL_SHIFTL_III(5,32,32, (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k), 3U))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we[0U] 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
            ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
               & (0U == (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
                ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
                   & (2U > (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem)) 
                   && (IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we))));
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k 
        = (3U & ((IData)(1U) - vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd[1U] 
        = (0xffU & (vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem 
                    >> (0x1fU & VL_SHIFTL_III(5,32,32, (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k), 3U))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we[1U] 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
            ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
               & (0U == (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
                ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
                   & (2U > (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem)) 
                   && (IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we))));
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k 
        = (3U & ((IData)(2U) - vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd[2U] 
        = (0xffU & (vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem 
                    >> (0x1fU & VL_SHIFTL_III(5,32,32, (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k), 3U))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we[2U] 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
            ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
               & (0U == (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
                ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
                   & (2U > (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem)) 
                   && (IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we))));
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k 
        = (3U & ((IData)(3U) - vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we[3U] 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
            ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
               & (0U == (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem))
                ? ((IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we) 
                   & (2U > (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k)))
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem)) 
                   && (IData)(tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd[3U] 
        = (0xffU & (vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem 
                    >> (0x1fU & VL_SHIFTL_III(5,32,32, (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k), 3U))));
    __Vtableidx1 = vlSelfRef.tb_c_program__DOT__dut__DOT__opcode_id;
    vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_id 
        = Vtb_c_program__ConstPool__TABLE_haef35db4_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__alu_src_id 
        = Vtb_c_program__ConstPool__TABLE_h73e45ba6_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_id 
        = Vtb_c_program__ConstPool__TABLE_h5c4cc0af_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_id 
        = Vtb_c_program__ConstPool__TABLE_h675ff796_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_id 
        = Vtb_c_program__ConstPool__TABLE_h81d70658_0
        [__Vtableidx1];
    tb_c_program__DOT__dut__DOT__imm_src_id = Vtb_c_program__ConstPool__TABLE_h42ded2fd_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__branch_id 
        = Vtb_c_program__ConstPool__TABLE_hff6fb0c7_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__jump_id 
        = Vtb_c_program__ConstPool__TABLE_h380a7dc1_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__jalr_id 
        = Vtb_c_program__ConstPool__TABLE_ha12b071a_0
        [__Vtableidx1];
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_ctrl__DOT__alu_op 
        = Vtb_c_program__ConstPool__TABLE_h5610fbfc_0
        [__Vtableidx1];
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0 
        = ((vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
            [(3U & ((IData)(3U) + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
            << 0x18U) | ((vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
                          [(3U & ((IData)(2U) + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
                          << 0x10U) | (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_id 
        = ((4U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
            ? ((2U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                ? 0U : ((1U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                         ? 0U : (((- (IData)((tb_c_program__DOT__dut__DOT__instr_id 
                                              >> 0x1fU))) 
                                  << 0x14U) | (((0xff000U 
                                                 & tb_c_program__DOT__dut__DOT__instr_id) 
                                                | (0x800U 
                                                   & (tb_c_program__DOT__dut__DOT__instr_id 
                                                      >> 9U))) 
                                               | (0x7feU 
                                                  & (tb_c_program__DOT__dut__DOT__instr_id 
                                                     >> 0x14U))))))
            : ((2U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                ? ((1U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                    ? (0xfffff000U & tb_c_program__DOT__dut__DOT__instr_id)
                    : (((- (IData)((tb_c_program__DOT__dut__DOT__instr_id 
                                    >> 0x1fU))) << 0xcU) 
                       | ((0x800U & (tb_c_program__DOT__dut__DOT__instr_id 
                                     << 4U)) | ((0x7e0U 
                                                 & (tb_c_program__DOT__dut__DOT__instr_id 
                                                    >> 0x14U)) 
                                                | (0x1eU 
                                                   & (tb_c_program__DOT__dut__DOT__instr_id 
                                                      >> 7U))))))
                : ((1U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                    ? (((- (IData)((tb_c_program__DOT__dut__DOT__instr_id 
                                    >> 0x1fU))) << 0xcU) 
                       | ((0xfe0U & (tb_c_program__DOT__dut__DOT__instr_id 
                                     >> 0x14U)) | (0x1fU 
                                                   & (tb_c_program__DOT__dut__DOT__instr_id 
                                                      >> 7U))))
                    : (((- (IData)((tb_c_program__DOT__dut__DOT__instr_id 
                                    >> 0x1fU))) << 0xcU) 
                       | (tb_c_program__DOT__dut__DOT__instr_id 
                          >> 0x14U)))));
    tb_c_program__DOT__dut__DOT__mem_rdata_mem = ((4U 
                                                   & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r))
                                                   ? 
                                                  ((2U 
                                                    & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r))
                                                    ? tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0
                                                    : 
                                                   ((1U 
                                                     & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r))
                                                     ? (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0)
                                                     : 
                                                    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
                                                    [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r]))
                                                   : 
                                                  ((2U 
                                                    & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r))
                                                    ? tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0
                                                    : 
                                                   ((1U 
                                                     & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r))
                                                     ? 
                                                    (((- (IData)(
                                                                 (1U 
                                                                  & (vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
                                                                     [
                                                                     (3U 
                                                                      & ((IData)(1U) 
                                                                         + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
                                                                     >> 7U)))) 
                                                      << 0x10U) 
                                                     | (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0))
                                                     : 
                                                    (((- (IData)(
                                                                 (1U 
                                                                  & (vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
                                                                     [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r] 
                                                                     >> 7U)))) 
                                                      << 8U) 
                                                     | vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
                                                     [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r]))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb))
            ? vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_wb
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb))
                ? tb_c_program__DOT__dut__DOT__mem_rdata_mem
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb))
                    ? vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_wb
                    : vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_wb)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_fwd 
        = ((1U == (IData)(tb_c_program__DOT__dut__DOT__forward_b))
            ? vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem
            : ((2U == (IData)(tb_c_program__DOT__dut__DOT__forward_b))
                ? vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb
                : vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_ex));
    tb_c_program__DOT__dut__DOT__rd1_fwd = ((1U == (IData)(tb_c_program__DOT__dut__DOT__forward_a))
                                             ? vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem
                                             : ((2U 
                                                 == (IData)(tb_c_program__DOT__dut__DOT__forward_a))
                                                 ? vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb
                                                 : vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_ex));
    tb_c_program__DOT__dut__DOT__alu_b_ex = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_src_ex)
                                              ? vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex
                                              : vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_fwd);
    tb_c_program__DOT__dut__DOT__pc_target_ex = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__jalr_ex)
                                                  ? 
                                                 (0xfffffffeU 
                                                  & (vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex 
                                                     + tb_c_program__DOT__dut__DOT__rd1_fwd))
                                                  : 
                                                 (vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex 
                                                  + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_ex));
    tb_c_program__DOT__dut__DOT__alu_a_ex = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex))
                                              ? tb_c_program__DOT__dut__DOT__rd1_fwd
                                              : ((1U 
                                                  == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex))
                                                  ? 0U
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex))
                                                   ? vlSelfRef.tb_c_program__DOT__dut__DOT__pc_ex
                                                   : tb_c_program__DOT__dut__DOT__rd1_fwd)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_ex 
        = ((8U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
            ? ((4U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                ? 0U : ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                         ? 0U : ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                                  ? ((tb_c_program__DOT__dut__DOT__alu_a_ex 
                                      < tb_c_program__DOT__dut__DOT__alu_b_ex)
                                      ? 1U : 0U) : 
                                 (VL_LTS_III(32, tb_c_program__DOT__dut__DOT__alu_a_ex, tb_c_program__DOT__dut__DOT__alu_b_ex)
                                   ? 1U : 0U)))) : 
           ((4U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
             ? ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                 ? ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                     ? VL_SHIFTRS_III(32,32,5, tb_c_program__DOT__dut__DOT__alu_a_ex, 
                                      (0x1fU & tb_c_program__DOT__dut__DOT__alu_b_ex))
                     : (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        >> (0x1fU & tb_c_program__DOT__dut__DOT__alu_b_ex)))
                 : ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                     ? (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        << (0x1fU & tb_c_program__DOT__dut__DOT__alu_b_ex))
                     : (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        ^ tb_c_program__DOT__dut__DOT__alu_b_ex)))
             : ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                 ? ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                     ? (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        | tb_c_program__DOT__dut__DOT__alu_b_ex)
                     : (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        & tb_c_program__DOT__dut__DOT__alu_b_ex))
                 : ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex))
                     ? (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        - tb_c_program__DOT__dut__DOT__alu_b_ex)
                     : (tb_c_program__DOT__dut__DOT__alu_a_ex 
                        + tb_c_program__DOT__dut__DOT__alu_b_ex)))));
    __Vtableidx2 = (((0U == vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_ex) 
                     << 4U) | ((8U & (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_ex 
                                      << 3U)) | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_ex)));
    tb_c_program__DOT__dut__DOT__u_bju__DOT__taken 
        = Vtb_c_program__ConstPool__TABLE_h12e66f01_0
        [__Vtableidx2];
    vlSelfRef.tb_c_program__DOT__dut__DOT__pc_src_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__jump_ex)
            ? 2U : (((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__branch_ex) 
                     & (IData)(tb_c_program__DOT__dut__DOT__u_bju__DOT__taken))
                     ? 1U : 0U));
    vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble 
        = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall) 
           | (0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__pc_src_ex)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__pc_next 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__pc_src_ex))
            ? ((IData)(4U) + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out)
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__pc_src_ex))
                ? tb_c_program__DOT__dut__DOT__pc_target_ex
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__pc_src_ex))
                    ? tb_c_program__DOT__dut__DOT__pc_target_ex
                    : ((IData)(4U) + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out))));
}

VL_ATTR_COLD void Vtb_c_program___024root___eval_triggers__stl(Vtb_c_program___024root* vlSelf);

VL_ATTR_COLD bool Vtb_c_program___024root___eval_phase__stl(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_phase__stl\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_c_program___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_c_program___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_c_program___024root___dump_triggers__act(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___dump_triggers__act\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_c_program.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_c_program___024root___dump_triggers__nba(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___dump_triggers__nba\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_c_program.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_c_program___024root___ctor_var_reset(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___ctor_var_reset\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_c_program__DOT__delay_ms = 0;
    vlSelf->tb_c_program__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__cycles = 0;
    vlSelf->tb_c_program__DOT__retired = 0;
    vlSelf->tb_c_program__DOT__lu_stalls = 0;
    vlSelf->tb_c_program__DOT__taken = 0;
    vlSelf->tb_c_program__DOT__loads = 0;
    vlSelf->tb_c_program__DOT__stores = 0;
    vlSelf->tb_c_program__DOT__v_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__v_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__v_mem = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__v_wb = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__hazard_stall = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__id_ex_bubble = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_result_mem = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__store_data_mem = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_plus4_mem = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__rd_mem = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__funct3_mem = VL_RAND_RESET_I(3);
    vlSelf->tb_c_program__DOT__dut__DOT__reg_we_mem = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__mem_we_mem = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__result_src_mem = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__reg_wd_wb = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__rd_wb = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__reg_we_wb = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_out = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_next = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__instr_if = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_src_ex = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_id = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_plus4_id = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__opcode_id = VL_RAND_RESET_I(7);
    vlSelf->tb_c_program__DOT__dut__DOT__funct7_id = VL_RAND_RESET_I(7);
    vlSelf->tb_c_program__DOT__dut__DOT__rs1_id = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__rs2_id = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__funct3_id = VL_RAND_RESET_I(3);
    vlSelf->tb_c_program__DOT__dut__DOT__imm_ext_id = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__reg_we_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_src_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__mem_we_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__branch_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__jump_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__jalr_id = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_a_src_id = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__result_src_id = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_ex = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_plus4_ex = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__rd1_ex = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__rd2_ex = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__imm_ext_ex = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__rd_ex = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__rs1_ex = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__rs2_ex = VL_RAND_RESET_I(5);
    vlSelf->tb_c_program__DOT__dut__DOT__funct3_ex = VL_RAND_RESET_I(3);
    vlSelf->tb_c_program__DOT__dut__DOT__reg_we_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_src_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__mem_we_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__branch_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__jump_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__jalr_ex = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_a_src_ex = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__result_src_ex = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_ctrl_ex = VL_RAND_RESET_I(4);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_result_ex = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__rd2_fwd = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__alu_result_wb = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__pc_plus4_wb = VL_RAND_RESET_I(32);
    vlSelf->tb_c_program__DOT__dut__DOT__result_src_wb = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_imem__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en = VL_RAND_RESET_I(1);
    vlSelf->tb_c_program__DOT__dut__DOT__u_ctrl__DOT__alu_op = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr[__Vi0] = VL_RAND_RESET_I(12);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we[__Vi0] = VL_RAND_RESET_I(1);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r = VL_RAND_RESET_I(2);
    vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_c_program__DOT__clk__0 = VL_RAND_RESET_I(1);
}
