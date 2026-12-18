li t3, 20
mv t2, t3
addi a0, a0, 1
addi t2, t2, -16
j 8
sub t3, t3, a0
li s0, 7

# EXPECTED
# sp : 16384
# t2 : 4
# a0 : 1
# s0 : 7
# t3 : 20
