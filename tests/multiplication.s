li a0, 12
li a1, 11
mv s0, zero
addi s0, s0, 1
mv s1, a1
beq s0, a0, 16
add s1, s1, a1
addi s0, s0, 1
j -12
sub s1, s1, a1


# EXPECTED
# sp : 16384
# s0 : 12
# s1 : 121
# a0 : 12
# a1 : 11

