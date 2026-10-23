// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_c_program.h for the primary calling header

#ifndef VERILATED_VTB_C_PROGRAM___024ROOT_H_
#define VERILATED_VTB_C_PROGRAM___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_c_program__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_c_program___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_c_program__DOT__clk;
        CData/*0:0*/ tb_c_program__DOT__rst_n;
        CData/*0:0*/ tb_c_program__DOT__v_id;
        CData/*0:0*/ tb_c_program__DOT__v_ex;
        CData/*0:0*/ tb_c_program__DOT__v_mem;
        CData/*0:0*/ tb_c_program__DOT__v_wb;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__hazard_stall;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__id_ex_bubble;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rd_mem;
        CData/*2:0*/ tb_c_program__DOT__dut__DOT__funct3_mem;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__reg_we_mem;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__mem_we_mem;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__result_src_mem;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rd_wb;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__reg_we_wb;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__redirect_taken_mem;
        CData/*6:0*/ tb_c_program__DOT__dut__DOT__opcode_id;
        CData/*6:0*/ tb_c_program__DOT__dut__DOT__funct7_id;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rs1_id;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rs2_id;
        CData/*2:0*/ tb_c_program__DOT__dut__DOT__funct3_id;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__reg_we_id;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__alu_src_id;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__mem_we_id;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__branch_id;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__jump_id;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__jalr_id;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__alu_a_src_id;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__result_src_id;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rd_ex;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rs1_ex;
        CData/*4:0*/ tb_c_program__DOT__dut__DOT__rs2_ex;
        CData/*2:0*/ tb_c_program__DOT__dut__DOT__funct3_ex;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__reg_we_ex;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__alu_src_ex;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__mem_we_ex;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__branch_ex;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__jump_ex;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__jalr_ex;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__alu_a_src_ex;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__result_src_ex;
        CData/*3:0*/ tb_c_program__DOT__dut__DOT__alu_ctrl_ex;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__forward_a;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__result_src_wb;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__u_ifid__DOT__valid;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__u_rf__DOT__wr_en;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__u_ctrl__DOT__alu_op;
        CData/*0:0*/ tb_c_program__DOT__dut__DOT__u_bju__DOT__taken;
        CData/*1:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__off_r;
        CData/*2:0*/ tb_c_program__DOT__dut__DOT__u_dmem__DOT__funct3_r;
        CData/*0:0*/ __Vdly__tb_c_program__DOT__dut__DOT__redirect_taken_mem;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_c_program__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_c_program__DOT__rst_n__0;
        CData/*0:0*/ __VactContinue;
        IData/*31:0*/ tb_c_program__DOT__delay_ms;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_result_mem;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__store_data_mem;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_plus4_mem;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__reg_wd_wb;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_out;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_next;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__instr_if;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__redirect_target_mem;
    };
    struct {
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_id;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_plus4_id;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__instr_id;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__imm_ext_id;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_ex;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_plus4_ex;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__rd1_ex;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__rd2_ex;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__imm_ext_ex;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_result_ex;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__rd1_fwd;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__rd2_fwd;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__alu_result_wb;
        IData/*31:0*/ tb_c_program__DOT__dut__DOT__pc_plus4_wb;
        IData/*31:0*/ __VactIterCount;
        QData/*63:0*/ tb_c_program__DOT__cycles;
        QData/*63:0*/ tb_c_program__DOT__retired;
        QData/*63:0*/ tb_c_program__DOT__lu_stalls;
        QData/*63:0*/ tb_c_program__DOT__taken;
        QData/*63:0*/ tb_c_program__DOT__loads;
        QData/*63:0*/ tb_c_program__DOT__stores;
        VlUnpacked<IData/*31:0*/, 4096> tb_c_program__DOT__dut__DOT__u_imem__DOT__mem;
        VlUnpacked<IData/*31:0*/, 32> tb_c_program__DOT__dut__DOT__u_rf__DOT__regs;
        VlUnpacked<SData/*11:0*/, 4> tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_addr;
        VlUnpacked<CData/*0:0*/, 4> tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_we;
        VlUnpacked<CData/*7:0*/, 4> tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_wd;
        VlUnpacked<CData/*7:0*/, 4> tb_c_program__DOT__dut__DOT__u_dmem__DOT__bank_rd;
        VlUnpacked<CData/*7:0*/, 4096> tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__0__KET____DOT__mem;
        VlUnpacked<CData/*7:0*/, 4096> tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__1__KET____DOT__mem;
        VlUnpacked<CData/*7:0*/, 4096> tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__2__KET____DOT__mem;
        VlUnpacked<CData/*7:0*/, 4096> tb_c_program__DOT__dut__DOT__u_dmem__DOT__g_bank__BRA__3__KET____DOT__mem;
    };
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hade99c77__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<3> __VactTriggered;
    VlTriggerVec<3> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_c_program__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_c_program___024root(Vtb_c_program__Syms* symsp, const char* v__name);
    ~Vtb_c_program___024root();
    VL_UNCOPYABLE(Vtb_c_program___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
