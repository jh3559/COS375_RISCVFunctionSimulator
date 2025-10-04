addi t0, zero, 0
addi t1, zero, 0
beq t0, t1, target
addi t2, zero, 1 # skipped
target:
addi t3, zero, 1 # executed
.word 0xfeedfeed
