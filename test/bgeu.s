addi t0, zero, -1
addi t1, zero, 0
bgeu t0, t1, target
addi t2, zero, 1 # skipped
target:
addi t3, zero, 1 # executed
addi t4, zero, -1
bgeu t0, t4, target
addi t5, zero, 1 # skipped
target:
addi t6, zero, 1 # executed
.word 0xfeedfeed
