addi a0, zero, 0
addi s0, zero, 8
beq a0, s0, 20
addi sp, sp, -8
sd a0, 0(sp)
addi a0, a0, 1
j -16
addi a0, a0, -1
blt a0, zero, 24
ld a1, 0(sp)
addi sp, sp, 8
addi a0, a0, -1
j -16


# EXPECTED
# sp : 16384
# s0 : 8
# a0 : -1
# a1 : 0