li a0, 53
li a1, 12
li ra, 500
addi sp, sp, -24
sd ra, 0(sp)
sd a0, 8(sp)
sd a1, 16(sp)
mv a1, a0
jal ra, 24 #32
ld a1, 16(sp)
add a0, a0, a1
ld ra, 0(sp)
addi sp, sp, 24
j 20

# sous routine calcul
bne a0, a1, 12 #52
add a1, a1, a0
addi a0, a0, -30
j -32

# EXPECTED
# ra : 500
# sp : 16384
# a0 : 35
# a1 : 12

