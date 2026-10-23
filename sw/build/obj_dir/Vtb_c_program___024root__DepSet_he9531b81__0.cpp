// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_c_program.h for the primary calling header

#include "Vtb_c_program__pch.h"
#include "Vtb_c_program___024root.h"

VL_ATTR_COLD void Vtb_c_program___024root___eval_initial__TOP(Vtb_c_program___024root* vlSelf);
VlCoroutine Vtb_c_program___024root___eval_initial__TOP__Vtiming__0(Vtb_c_program___024root* vlSelf);
VlCoroutine Vtb_c_program___024root___eval_initial__TOP__Vtiming__1(Vtb_c_program___024root* vlSelf);

void Vtb_c_program___024root___eval_initial(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_initial\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_c_program___024root___eval_initial__TOP(vlSelf);
    Vtb_c_program___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_c_program___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_c_program__DOT__clk__0 
        = vlSelfRef.tb_c_program__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_c_program__DOT__rst_n__0 
        = vlSelfRef.tb_c_program__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_c_program___024root___eval_initial__TOP__Vtiming__0(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VtrigSched_hade99c77__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_c_program.clk)", 
                                                         "tb_c_program.sv", 
                                                         20);
    co_await vlSelfRef.__VtrigSched_hade99c77__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_c_program.clk)", 
                                                         "tb_c_program.sv", 
                                                         20);
    co_await vlSelfRef.__VtrigSched_hade99c77__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_c_program.clk)", 
                                                         "tb_c_program.sv", 
                                                         20);
    co_await vlSelfRef.__VtrigSched_hade99c77__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_c_program.clk)", 
                                                         "tb_c_program.sv", 
                                                         20);
    co_await vlSelfRef.__VtrigSched_hade99c77__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_c_program.clk)", 
                                                         "tb_c_program.sv", 
                                                         20);
    vlSelfRef.tb_c_program__DOT__rst_n = 1U;
}

VL_INLINE_OPT VlCoroutine Vtb_c_program___024root___eval_initial__TOP__Vtiming__1(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x1388ULL, 
                                             nullptr, 
                                             "tb_c_program.sv", 
                                             15);
        vlSelfRef.tb_c_program__DOT__clk = (1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__clk)));
    }
}

void Vtb_c_program___024root___eval_act(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_act\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_c_program___024root___nba_sequent__TOP__0(Vtb_c_program___024root* vlSelf);
void Vtb_c_program___024root___nba_sequent__TOP__1(Vtb_c_program___024root* vlSelf);
void Vtb_c_program___024root___nba_sequent__TOP__2(Vtb_c_program___024root* vlSelf);
void Vtb_c_program___024root___nba_sequent__TOP__3(Vtb_c_program___024root* vlSelf);
void Vtb_c_program___024root___nba_comb__TOP__0(Vtb_c_program___024root* vlSelf);

void Vtb_c_program___024root___eval_nba(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_nba\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_c_program___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((3ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_c_program___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_c_program___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((3ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_c_program___024root___nba_sequent__TOP__3(vlSelf);
        Vtb_c_program___024root___nba_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_c_program___024root___nba_sequent__TOP__0(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___nba_sequent__TOP__0\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*1:0*/ tb_c_program__DOT__dut__DOT__forward_b;
    tb_c_program__DOT__dut__DOT__forward_b = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__mem_rdata_mem;
    tb_c_program__DOT__dut__DOT__mem_rdata_mem = 0;
    CData/*0:0*/ tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we;
    tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we = 0;
    CData/*1:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT__unnamedblk1__DOT__unnamedblk2__DOT__k = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0 = 0;
    SData/*15:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0;
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0 = 0;
    IData/*31:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 = 0;
    CData/*4:0*/ __VdlyDim0__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0;
    __VdlyDim0__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 = 0;
    SData/*11:0*/ __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0;
    __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v0;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 = 0;
    SData/*11:0*/ __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0;
    __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v1;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v1 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 = 0;
    SData/*11:0*/ __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0;
    __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v2;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v2 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 = 0;
    SData/*11:0*/ __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0;
    __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v3;
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v3 = 0;
    // Body
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 = 0U;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 = 0U;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 = 0U;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 = 0U;
    __VdlySet__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 = 0U;
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we
        [0U]) {
        __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd
            [0U];
        __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
            [0U];
        __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0 = 1U;
    }
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we
        [1U]) {
        __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd
            [1U];
        __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
            [1U];
        __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0 = 1U;
    }
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we
        [2U]) {
        __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd
            [2U];
        __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
            [2U];
        __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0 = 1U;
    }
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we
        [3U]) {
        __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd
            [3U];
        __VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
            [3U];
        __VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0 = 1U;
    }
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v0 
        = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem
        [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
        [0U]];
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v1 
        = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem
        [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
        [1U]];
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v2 
        = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem
        [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
        [2U]];
    __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v3 
        = vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem
        [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr
        [3U]];
    if (vlSelfRef.tb_c_program__DOT__rst_n) {
        vlSelfRef.tb_c_program__DOT__cycles = (1ULL 
                                               + vlSelfRef.tb_c_program__DOT__cycles);
        if (vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem) {
            vlSelfRef.tb_c_program__DOT__taken = (1ULL 
                                                  + vlSelfRef.tb_c_program__DOT__taken);
        }
        if (((IData)(vlSelfRef.tb_c_program__DOT__v_mem) 
             & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem))) {
            vlSelfRef.tb_c_program__DOT__stores = (1ULL 
                                                   + vlSelfRef.tb_c_program__DOT__stores);
        }
        if (((IData)(vlSelfRef.tb_c_program__DOT__v_mem) 
             & (1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_mem)))) {
            vlSelfRef.tb_c_program__DOT__loads = (1ULL 
                                                  + vlSelfRef.tb_c_program__DOT__loads);
        }
        if (vlSelfRef.tb_c_program__DOT__v_wb) {
            vlSelfRef.tb_c_program__DOT__retired = 
                (1ULL + vlSelfRef.tb_c_program__DOT__retired);
        }
        vlSelfRef.tb_c_program__DOT__v_wb = vlSelfRef.tb_c_program__DOT__v_mem;
        if (vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall) {
            vlSelfRef.tb_c_program__DOT__lu_stalls 
                = (1ULL + vlSelfRef.tb_c_program__DOT__lu_stalls);
        }
        if (VL_UNLIKELY(((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem) 
                         & (0xfffffff4U == vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem)))) {
            VL_WRITEF_NX("%c",0,8,(0xffU & vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem));
        }
        vlSelfRef.tb_c_program__DOT__v_mem = ((~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)) 
                                              & (IData)(vlSelfRef.tb_c_program__DOT__v_ex));
        if (VL_UNLIKELY((((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem) 
                          & (0xfffffffcU == vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem)) 
                         & VL_LTS_III(32, 0U, vlSelfRef.tb_c_program__DOT__delay_ms)))) {
            Verilated::runFlushCallbacks();
            (void)VL_SYSTEM_IN(VL_SFORMATF_N_NX("sleep %0d.%03d",0,
                                                32,
                                                VL_DIVS_III(32, vlSelfRef.tb_c_program__DOT__delay_ms, (IData)(0x3e8U)),
                                                32,
                                                VL_MODDIVS_III(32, vlSelfRef.tb_c_program__DOT__delay_ms, (IData)(0x3e8U))) );
        }
        if (VL_UNLIKELY(((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem) 
                         & (0xfffffff8U == vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem)))) {
            VL_WRITEF_NX("\n===============================\nEXIT code    : %0#\nInstructions : %0d\nCycles       : %0d\nCPI          : %f\nLoad-use stalls : %0d\nTaken br/jumps  : %0d (flushes)\nLoads / Stores  : %0d / %0d\n===============================\n",0,
                         32,vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem,
                         64,vlSelfRef.tb_c_program__DOT__retired,
                         64,vlSelfRef.tb_c_program__DOT__cycles,
                         64,(VL_ISTOR_D_Q(64, vlSelfRef.tb_c_program__DOT__cycles) 
                             / VL_ISTOR_D_Q(64, vlSelfRef.tb_c_program__DOT__retired)),
                         64,vlSelfRef.tb_c_program__DOT__lu_stalls,
                         64,vlSelfRef.tb_c_program__DOT__taken,
                         64,vlSelfRef.tb_c_program__DOT__loads,
                         64,vlSelfRef.tb_c_program__DOT__stores);
            VL_FINISH_MT("tb_c_program.sv", 52, "");
        }
        if (VL_UNLIKELY(VL_LTES_IQQ(64, 0xbebc200ULL, vlSelfRef.tb_c_program__DOT__cycles))) {
            VL_WRITEF_NX("TIMEOUT\n",0);
            VL_FINISH_MT("tb_c_program.sv", 54, "");
        }
        vlSelfRef.tb_c_program__DOT__v_ex = ((~ ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall) 
                                                 | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem))) 
                                             & (IData)(vlSelfRef.tb_c_program__DOT__v_id));
        vlSelfRef.tb_c_program__DOT__v_id = (1U & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall)
                                                    ? (IData)(vlSelfRef.tb_c_program__DOT__v_id)
                                                    : 
                                                   (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem))));
    }
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en) {
        __VdlyVal__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb;
        __VdlyDim0__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb;
        __VdlySet__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0 = 1U;
    }
    vlSelfRef.tb_c_program__DOT__dut__DOT__alu_src_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble))) 
               && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_src_id)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r 
        = vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem;
    vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_wb 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_mem));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r 
        = (3U & vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem);
    if (__VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem[__VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0] 
            = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem__v0;
    }
    if (__VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem[__VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0] 
            = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem__v0;
    }
    if (__VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem[__VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0] 
            = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem__v0;
    }
    if (__VdlySet__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem[__VdlyDim0__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0] 
            = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem__v0;
    }
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd[0U] 
        = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v0;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd[1U] 
        = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v1;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd[2U] 
        = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v2;
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd[3U] 
        = __VdlyVal__tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd__v3;
    if (vlSelfRef.tb_c_program__DOT__rst_n) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_id;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_ex 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_ex 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id;
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex 
            = ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_ctrl__DOT__alu_op))
                ? ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_ctrl__DOT__alu_op))
                    ? 0U : ((4U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                             ? ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                                 ? ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                                     ? 2U : 3U) : (
                                                   (1U 
                                                    & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                                                    ? 
                                                   ((0x20U 
                                                     & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct7_id))
                                                     ? 7U
                                                     : 6U)
                                                    : 4U))
                             : ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                                 ? ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                                     ? 9U : 8U) : (
                                                   (1U 
                                                    & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                                                    ? 5U
                                                    : 
                                                   (((0x33U 
                                                      == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__opcode_id)) 
                                                     & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct7_id) 
                                                        >> 5U))
                                                     ? 1U
                                                     : 0U)))))
                : ((1U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_ctrl__DOT__alu_op))
                    ? ((4U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                        ? ((2U & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id))
                            ? 9U : 8U) : 1U) : 0U));
        vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_mem;
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_wb 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem;
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_wb 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_mem;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_ex 
            = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id))
                ? 0U : (((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en) 
                         & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb) 
                            == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id)))
                         ? vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb
                         : vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs
                        [vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id]));
        vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_ex 
            = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id))
                ? 0U : (((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en) 
                         & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb) 
                            == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id)))
                         ? vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb
                         : vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs
                        [vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id]));
    } else {
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_ctrl_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_wb = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_wb = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_ex = 0U;
    }
    if (__VdlySet__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__regs[__VdlyDim0__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0] 
            = __VdlyVal__tb_c_program__DOT__dut__DOT__u_rf__DOT__regs__v0;
    }
    if ((1U & ((~ (IData)(vlSelfRef.tb_c_program__DOT__rst_n)) 
               | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_mem = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_mem = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem = 0U;
    } else {
        vlSelfRef.tb_c_program__DOT__dut__DOT__store_data_mem 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_fwd;
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_mem 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_ex;
        vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_mem 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_ex;
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_mem 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_ex;
        vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_ex;
    }
    vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb = 
        ((IData)(vlSelfRef.tb_c_program__DOT__rst_n)
          ? (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem)
          : 0U);
    vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem = 
        ((1U & ((~ (IData)(vlSelfRef.tb_c_program__DOT__rst_n)) 
                | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))
          ? 0U : (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex));
    if (vlSelfRef.tb_c_program__DOT__rst_n) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_ex 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id;
        vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_ex 
            = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble)
                ? 0U : (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_id));
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_ex 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_id;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex 
            = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid)
                ? (0x1fU & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
                            >> 7U)) : 0U);
    } else {
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_ex = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex = 0U;
    }
    if ((1U & ((~ (IData)(vlSelfRef.tb_c_program__DOT__rst_n)) 
               | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_id = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid = 0U;
    } else if ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall)))) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_id 
            = ((IData)(4U) + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out);
        vlSelfRef.tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid = 1U;
    }
    vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem 
        = ((1U & (~ ((~ (IData)(vlSelfRef.tb_c_program__DOT__rst_n)) 
                     | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))) 
           && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_ex));
    vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_mem 
        = ((1U & (~ ((~ (IData)(vlSelfRef.tb_c_program__DOT__rst_n)) 
                     | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))) 
           && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_ex));
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0 
        = ((vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
            [(3U & ((IData)(1U) + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
            << 8U) | vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
           [vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r]);
    tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgExtracted_h6f8b6439__0 
        = ((vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
            [(3U & ((IData)(3U) + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
            << 0x18U) | ((vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd
                          [(3U & ((IData)(2U) + (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r)))] 
                          << 0x10U) | (IData)(tb_c_program__DOT__dut__DOT__u_dmem__DOT____VdfgRegularize_heb88662a_1_0)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble))) 
               && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_id)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble))) 
               && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_id)));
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
    tb_c_program__DOT__dut__DOT____Vcellinp__u_dmem__we 
        = ((0xfffffffU != (vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem 
                           >> 4U)) & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__mem_we_mem));
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en 
        = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_wb) 
           & (0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb 
        = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb))
            ? vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_wb
            : ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb))
                ? tb_c_program__DOT__dut__DOT__mem_rdata_mem
                : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_wb))
                    ? vlSelfRef.tb_c_program__DOT__dut__DOT__pc_plus4_wb
                    : vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_wb)));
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
    vlSelfRef.tb_c_program__DOT__dut__DOT__forward_a 
        = ((((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_mem) 
             & (0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem))) 
            & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_mem) 
               == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_ex)))
            ? 1U : ((((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__reg_we_wb) 
                      & (0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb))) 
                     & ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_wb) 
                        == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_ex)))
                     ? 2U : 0U));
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
    vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_fwd 
        = ((1U == (IData)(tb_c_program__DOT__dut__DOT__forward_b))
            ? vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem
            : ((2U == (IData)(tb_c_program__DOT__dut__DOT__forward_b))
                ? vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb
                : vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_ex));
    if ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall)))) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__u_imem__DOT__mem
            [(0xfffU & (vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out 
                        >> 2U))];
    }
    if (vlSelfRef.tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct3_id 
            = (7U & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
                     >> 0xcU));
        vlSelfRef.tb_c_program__DOT__dut__DOT__funct7_id 
            = (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if 
               >> 0x19U);
        vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__instr_if;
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
        vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id = 0x13U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__opcode_id = 0x13U;
    }
}

VL_INLINE_OPT void Vtb_c_program___024root___nba_sequent__TOP__1(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___nba_sequent__TOP__1\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_c_program__DOT__dut__DOT__redirect_taken_mem 
        = vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem;
    if (vlSelfRef.tb_c_program__DOT__rst_n) {
        if (vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem) {
            vlSelfRef.__Vdly__tb_c_program__DOT__dut__DOT__redirect_taken_mem = 0U;
            vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_target_mem = 0U;
        } else {
            vlSelfRef.__Vdly__tb_c_program__DOT__dut__DOT__redirect_taken_mem 
                = (0U != ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__jump_ex)
                           ? 2U : (((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__branch_ex) 
                                    & (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__u_bju__DOT__taken))
                                    ? 1U : 0U)));
            vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_target_mem 
                = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__jalr_ex)
                    ? (0xfffffffeU & (vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex 
                                      + vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_fwd))
                    : (vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex 
                       + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_ex));
        }
    } else {
        vlSelfRef.__Vdly__tb_c_program__DOT__dut__DOT__redirect_taken_mem = 0U;
        vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_target_mem = 0U;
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

VL_INLINE_OPT void Vtb_c_program___024root___nba_sequent__TOP__2(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___nba_sequent__TOP__2\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*2:0*/ tb_c_program__DOT__dut__DOT__imm_src_id;
    tb_c_program__DOT__dut__DOT__imm_src_id = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_a_ex;
    tb_c_program__DOT__dut__DOT__alu_a_ex = 0;
    IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_b_ex;
    tb_c_program__DOT__dut__DOT__alu_b_ex = 0;
    CData/*6:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    CData/*4:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    // Body
    vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_fwd 
        = ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__forward_a))
            ? vlSelfRef.tb_c_program__DOT__dut__DOT__alu_result_mem
            : ((2U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__forward_a))
                ? vlSelfRef.tb_c_program__DOT__dut__DOT__reg_wd_wb
                : vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_ex));
    vlSelfRef.tb_c_program__DOT__dut__DOT__jump_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble))) 
               && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__jump_id)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__branch_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble))) 
               && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__branch_id)));
    vlSelfRef.tb_c_program__DOT__dut__DOT__jalr_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n) 
           && ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble))) 
               && (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__jalr_id)));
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
    vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex 
        = ((IData)(vlSelfRef.tb_c_program__DOT__rst_n)
            ? vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_id
            : 0U);
    tb_c_program__DOT__dut__DOT__alu_b_ex = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_src_ex)
                                              ? vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_ex
                                              : vlSelfRef.tb_c_program__DOT__dut__DOT__rd2_fwd);
    vlSelfRef.tb_c_program__DOT__dut__DOT__imm_ext_id 
        = ((4U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
            ? ((2U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                ? 0U : ((1U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                         ? 0U : (((- (IData)((vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                              >> 0x1fU))) 
                                  << 0x14U) | (((0xff000U 
                                                 & vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id) 
                                                | (0x800U 
                                                   & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                                      >> 9U))) 
                                               | (0x7feU 
                                                  & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                                     >> 0x14U))))))
            : ((2U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                ? ((1U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                    ? (0xfffff000U & vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id)
                    : (((- (IData)((vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                    >> 0x1fU))) << 0xcU) 
                       | ((0x800U & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                     << 4U)) | ((0x7e0U 
                                                 & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                                    >> 0x14U)) 
                                                | (0x1eU 
                                                   & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                                      >> 7U))))))
                : ((1U & (IData)(tb_c_program__DOT__dut__DOT__imm_src_id))
                    ? (((- (IData)((vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                    >> 0x1fU))) << 0xcU) 
                       | ((0xfe0U & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                     >> 0x14U)) | (0x1fU 
                                                   & (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                                      >> 7U))))
                    : (((- (IData)((vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                                    >> 0x1fU))) << 0xcU) 
                       | (vlSelfRef.tb_c_program__DOT__dut__DOT__instr_id 
                          >> 0x14U)))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__pc_ex = 
        ((IData)(vlSelfRef.tb_c_program__DOT__rst_n)
          ? vlSelfRef.tb_c_program__DOT__dut__DOT__pc_id
          : 0U);
    tb_c_program__DOT__dut__DOT__alu_a_ex = ((0U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex))
                                              ? vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_fwd
                                              : ((1U 
                                                  == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex))
                                                  ? 0U
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__alu_a_src_ex))
                                                   ? vlSelfRef.tb_c_program__DOT__dut__DOT__pc_ex
                                                   : vlSelfRef.tb_c_program__DOT__dut__DOT__rd1_fwd)));
    if ((1U & ((~ (IData)(vlSelfRef.tb_c_program__DOT__rst_n)) 
               | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_id = 0U;
    } else if ((1U & (~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall)))) {
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_id 
            = vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out;
    }
    if (vlSelfRef.tb_c_program__DOT__rst_n) {
        if ((1U & ((~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall)) 
                   | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)))) {
            vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out 
                = vlSelfRef.tb_c_program__DOT__dut__DOT__pc_next;
        }
    } else {
        vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out = 0U;
    }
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
    vlSelfRef.tb_c_program__DOT__dut__DOT__u_bju__DOT__taken 
        = Vtb_c_program__ConstPool__TABLE_h12e66f01_0
        [__Vtableidx2];
}

VL_INLINE_OPT void Vtb_c_program___024root___nba_sequent__TOP__3(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___nba_sequent__TOP__3\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem 
        = vlSelfRef.__Vdly__tb_c_program__DOT__dut__DOT__redirect_taken_mem;
}

VL_INLINE_OPT void Vtb_c_program___024root___nba_comb__TOP__0(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___nba_comb__TOP__0\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_c_program__DOT__dut__DOT__pc_next 
        = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)
            ? ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)
                ? vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_target_mem
                : ((IData)(4U) + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out))
            : ((IData)(4U) + vlSelfRef.tb_c_program__DOT__dut__DOT__pc_out));
    vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall 
        = ((~ (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem)) 
           & ((1U == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__result_src_ex)) 
              & ((0U != (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex)) 
                 & (((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex) 
                     == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs1_id)) 
                    | ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rd_ex) 
                       == (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__rs2_id))))));
    vlSelfRef.tb_c_program__DOT__dut__DOT__id_ex_bubble 
        = ((IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__hazard_stall) 
           | (IData)(vlSelfRef.tb_c_program__DOT__dut__DOT__redirect_taken_mem));
}

void Vtb_c_program___024root___timing_resume(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___timing_resume\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hade99c77__0.resume(
                                                   "@(posedge tb_c_program.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_c_program___024root___timing_commit(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___timing_commit\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hade99c77__0.commit(
                                                   "@(posedge tb_c_program.clk)");
    }
}

void Vtb_c_program___024root___eval_triggers__act(Vtb_c_program___024root* vlSelf);

bool Vtb_c_program___024root___eval_phase__act(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_phase__act\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<3> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_c_program___024root___eval_triggers__act(vlSelf);
    Vtb_c_program___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_c_program___024root___timing_resume(vlSelf);
        Vtb_c_program___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_c_program___024root___eval_phase__nba(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_phase__nba\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_c_program___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_c_program___024root___dump_triggers__nba(Vtb_c_program___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_c_program___024root___dump_triggers__act(Vtb_c_program___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_c_program___024root___eval(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_c_program___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb_c_program.sv", 4, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_c_program___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb_c_program.sv", 4, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_c_program___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_c_program___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_c_program___024root___eval_debug_assertions(Vtb_c_program___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_c_program__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_c_program___024root___eval_debug_assertions\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
