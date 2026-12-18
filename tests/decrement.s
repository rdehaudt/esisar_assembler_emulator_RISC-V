mv t0, zero
li t1, 10
li t2, 1
bge zero, t1, 12
sub t1, t1, t2
j -8
mv a0, t1

# EXPECTED
# zero : 0
# sp : 16384
# t0 : 0
# t1 : 0
# t2 : 1
# a0 : 0

