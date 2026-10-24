    .section .text
    .globl _start

# Memory-mapped console and exit ports
.equ CONSOLE, 0xFFFFFFF4
.equ EXITREG, 0xFFFFFFF8

_start:
    # Initialize stack pointer and data pointer
    la sp, _stack_top
    la s0, scratch_mem

    li s11, 0          # Error count (must be 0 at end)
    li s10, 0          # Tests passed bitmask

    # ----------------------------------------------------
    # Test 1: load -> ALU consumer at distance 1
    # ----------------------------------------------------
    li t0, 100
    sw t0, 0(s0)
    lw t1, 0(s0)
    addi t2, t1, 15    # dist 1: load in EX/MEM, ALU in ID
    li t3, 115
    bne t2, t3, fail_1
    ori s10, s10, (1 << 0)
    j test_2
fail_1:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 2: load -> ALU consumer at distance 2
    # ----------------------------------------------------
test_2:
    li t0, 200
    sw t0, 4(s0)
    lw t1, 4(s0)
    nop
    addi t2, t1, 25    # dist 2
    li t3, 225
    bne t2, t3, fail_2
    ori s10, s10, (1 << 1)
    j test_3
fail_2:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 3: load -> ALU consumer at distance 3
    # ----------------------------------------------------
test_3:
    li t0, 300
    sw t0, 8(s0)
    lw t1, 8(s0)
    nop
    nop
    addi t2, t1, 35    # dist 3
    li t3, 335
    bne t2, t3, fail_3
    ori s10, s10, (1 << 2)
    j test_4
fail_3:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 4: load -> store-data (SW rs2) at distance 1
    # ----------------------------------------------------
test_4:
    li t0, 400
    sw t0, 12(s0)
    lw t1, 12(s0)
    sw t1, 16(s0)      # dist 1: t1 forwarded as store data
    lw t2, 16(s0)
    li t3, 400
    bne t2, t3, fail_4
    ori s10, s10, (1 << 3)
    j test_5
fail_4:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 5: load -> store-data (SW rs2) at distance 2
    # ----------------------------------------------------
test_5:
    li t0, 500
    sw t0, 20(s0)
    lw t1, 20(s0)
    nop
    sw t1, 24(s0)      # dist 2
    lw t2, 24(s0)
    li t3, 500
    bne t2, t3, fail_5
    ori s10, s10, (1 << 4)
    j test_6
fail_5:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 6: load -> BEQ/BNE/BLT operand at distance 1
    # ----------------------------------------------------
test_6:
    # 6a: BEQ dist 1
    li t0, 600
    sw t0, 28(s0)
    lw t1, 28(s0)
    li t2, 600
    beq t1, t2, pass_6a
    j fail_6
pass_6a:
    # 6b: BNE dist 1
    li t0, 601
    sw t0, 32(s0)
    lw t1, 32(s0)
    li t2, 999
    bne t1, t2, pass_6b
    j fail_6
pass_6b:
    # 6c: BLT dist 1
    li t0, 50
    sw t0, 36(s0)
    lw t1, 36(s0)
    li t2, 100
    blt t1, t2, pass_6c
    j fail_6
pass_6c:
    ori s10, s10, (1 << 5)
    j test_7
fail_6:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 7: load -> BEQ/BNE/BLT operand at distance 2
    # ----------------------------------------------------
test_7:
    li t0, 700
    sw t0, 40(s0)
    lw t1, 40(s0)
    nop
    li t2, 700
    beq t1, t2, pass_7
    j fail_7
pass_7:
    ori s10, s10, (1 << 6)
    j test_8
fail_7:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 8: load -> BEQ/BNE/BLT operand at distance 3
    # ----------------------------------------------------
test_8:
    li t0, 800
    sw t0, 44(s0)
    lw t1, 44(s0)
    nop
    nop
    li t2, 800
    beq t1, t2, pass_8
    j fail_8
pass_8:
    ori s10, s10, (1 << 7)
    j test_9
fail_8:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 9: load -> JALR rs1 at distance 1
    # ----------------------------------------------------
test_9:
    la t0, target_9
    sw t0, 48(s0)
    lw t1, 48(s0)
    jalr x0, 0(t1)     # dist 1
    j fail_9
target_9:
    ori s10, s10, (1 << 8)
    j test_10
fail_9:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 10: load -> JALR rs1 at distance 2
    # ----------------------------------------------------
test_10:
    la t0, target_10
    sw t0, 52(s0)
    lw t1, 52(s0)
    nop
    jalr x0, 0(t1)     # dist 2
    j fail_10
target_10:
    ori s10, s10, (1 << 9)
    j test_11
fail_10:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 11: back-to-back dependent ALU ops
    # ----------------------------------------------------
test_11:
    li t1, 10
    addi t2, t1, 20     # 30 (dist 1)
    sub  t3, t2, t1     # 20 (dist 1)
    slli t4, t3, 2      # 80 (dist 1)
    xor  t5, t4, t2     # 80 ^ 30 = 78 (dist 1)
    li   t6, 78
    bne  t5, t6, fail_11
    ori s10, s10, (1 << 10)
    j test_12
fail_11:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 12: a branch immediately after a branch
    # ----------------------------------------------------
test_12:
    li t1, 1
    li t2, 2
    beq t1, t2, fail_12   # not taken
    beq t1, t1, pass_12   # taken immediately after untaken
    j fail_12
pass_12:
    li t6, (1 << 11)
    or s10, s10, t6
    j test_13
fail_12:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 13: a load in the shadow of a taken branch
    # ----------------------------------------------------
test_13:
    li t1, 1300
    sw t1, 56(s0)
    li t2, 0
    beq x0, x0, target_13  # taken branch
    lw t2, 56(s0)         # shadow load: MUST NEVER COMMIT OR OVERWRITE T2
    addi t2, t2, 999
target_13:
    bne t2, x0, fail_13    # if shadow load committed, t2 != 0
    li t6, (1 << 12)
    or s10, s10, t6
    j test_14
fail_13:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 14: JAL right after a taken branch (must be squashed)
    # ----------------------------------------------------
test_14:
    li t1, 0
    beq x0, x0, target_14       # taken branch
    jal x0, shadow_target_14    # shadow JAL: MUST BE SQUASHED!
    addi t1, t1, 100
shadow_target_14:
    addi t1, t1, 200            # if shadow JAL executed, t1 would change
target_14:
    bne t1, x0, fail_14         # t1 must remain 0
    li t6, (1 << 13)
    or s10, s10, t6
    j test_15
fail_14:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 15: JAL right after a load-use stall
    # ----------------------------------------------------
test_15:
    li t0, 500
    sw t0, 60(s0)
    lw t1, 60(s0)
    addi t2, t1, 50             # load-use stall dist 1!
    jal x1, target_15           # JAL right after load-use consumer
link_addr_15:
    addi t2, t2, 999            # squashed sequential; link address = link_addr_15 (PC + 4)
target_15:
    li t3, 550
    bne t2, t3, fail_15
    la t4, link_addr_15
    bne x1, t4, fail_15
    li t6, (1 << 14)
    or s10, s10, t6
    j test_16
fail_15:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 16: Back-to-back JALs
    # ----------------------------------------------------
test_16:
    li t1, 10
    jal x1, target_16a          # JAL 1
    addi t1, t1, 999            # squashed
target_16a:
    jal x2, target_16b          # JAL 2 back-to-back!
    addi t1, t1, 999            # squashed
target_16b:
    addi t1, t1, 20             # t1 = 30
    li t2, 30
    bne t1, t2, fail_16
    li t6, (1 << 15)
    or s10, s10, t6
    j test_17
fail_16:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 17: JAL with rd=x0 and rd!=x0
    # ----------------------------------------------------
test_17:
    li t1, 55
    jal x0, target_17_x0        # rd = x0
    addi t1, t1, 999            # squashed
target_17_x0:
    bne x0, x0, fail_17         # x0 must remain 0
    jal x3, target_17_rd        # rd = x3 != x0
link_addr_17:
    addi t1, t1, 999            # squashed sequential; link address = link_addr_17 (PC + 4)
target_17_rd:
    la t2, link_addr_17
    bne x3, t2, fail_17         # x3 must hold link address (PC + 4)
    li t6, (1 << 16)
    or s10, s10, t6
    j test_18
fail_17:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 18: JAL to the next instruction
    # ----------------------------------------------------
test_18:
    li t1, 77
    jal x0, target_18_next      # jumps to immediately following instruction
target_18_next:
    addi t1, t1, 33             # t1 = 110
    li t2, 110
    bne t1, t2, fail_18
    li t6, (1 << 17)
    or s10, s10, t6
    j test_19
fail_18:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 19: (a) taken BEQ followed immediately by JAL (target != branch target, rd = x1, check x1 unchanged)
    # ----------------------------------------------------
test_19:
    li x1, 0x12345678           # Sentinel value in x1
    li t1, 42
    li t2, 42
    beq t1, t2, target_19_beq   # Taken BEQ
    jal x1, wrong_target_19_jal # Immediately behind BEQ: MUST NOT REDIRECT, MUST NOT WRITE X1!
    nop
    nop
wrong_target_19_jal:
    # If JAL redirected here, fail!
    j fail_19
target_19_beq:
    # Check that x1 is still exactly the sentinel value
    li t3, 0x12345678
    bne x1, t3, fail_19
    li t6, (1 << 18)
    or s10, s10, t6
    j test_20
fail_19:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 20: (b) taken JALR followed immediately by JAL (same checks)
    # ----------------------------------------------------
test_20:
    li x1, 0x87654321           # Sentinel value in x1
    la t0, target_20_jalr
    jalr x0, 0(t0)              # Taken JALR (rd=x0)
    jal x1, wrong_target_20_jal # Immediately behind JALR: MUST NOT REDIRECT, MUST NOT WRITE X1!
    nop
    nop
wrong_target_20_jal:
    # If JAL redirected here, fail!
    j fail_20
target_20_jalr:
    # Check that x1 is still exactly the sentinel value
    li t3, 0x87654321
    bne x1, t3, fail_20
    li t6, (1 << 19)
    or s10, s10, t6
    j test_21
fail_20:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 21: (c) not-taken branch followed by JAL (JAL must redirect normally)
    # ----------------------------------------------------
test_21:
    li t1, 10
    li t2, 20
    li t4, 0
    beq t1, t2, fail_21         # NOT taken (10 != 20)
    jal x3, target_21_jal       # Follows untaken branch: MUST REDIRECT NORMALLY!
link_addr_21:
    addi t4, t4, 999            # Squashed sequential instruction
    j fail_21
target_21_jal:
    # Verify we arrived at target_21_jal, t4 is still 0 (link_addr_21 was squashed),
    # and x3 holds link_addr_21
    bne t4, x0, fail_21
    la t5, link_addr_21
    bne x3, t5, fail_21
    li t6, (1 << 20)
    or s10, s10, t6
    j test_22
fail_21:
    addi s11, s11, 1

    # ----------------------------------------------------
    # Test 22: (d) JAL two instructions behind a taken branch
    # ----------------------------------------------------
test_22:
    li x1, 0xCAFEBABE           # Sentinel in x1
    li t1, 55
    li t2, 55
    beq t1, t2, target_22_beq   # Taken branch
    nop                         # 1st instruction behind branch (shadow)
    jal x1, wrong_target_22_jal # 2nd instruction behind branch: MUST BE SQUASHED!
    nop
wrong_target_22_jal:
    # If JAL redirected here, fail!
    j fail_22
target_22_beq:
    # Verify that x1 is still exactly the sentinel value
    li t3, 0xCAFEBABE
    bne x1, t3, fail_22
    li t6, (1 << 21)
    or s10, s10, t6
    j finish_test
fail_22:
    addi s11, s11, 1

finish_test:
    # Print results to console
    # Write error count to EXITREG (0 = all passed)
    li t0, EXITREG
    sw s11, 0(t0)

loop_end:
    j loop_end

    .section .bss
    .align 4
scratch_mem:
    .space 256
    .space 1024
_stack_top:
