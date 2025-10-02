addi t0, zero, 1
slli t0, t0, 56
addi t1, t1, -1
srli t1, t1, 32
add t2, t0, t1
addi t3, zero, 1
sraiw t4, t2, t3 
.word 0xfeedfeed
