addi t0, zero, -1
addi t1, zero, 0
bltu t1, t0, target
addi t2, zero, 1 # skipped
target:
addi t3, zero, 1 # executed
.word 0xfeedfeed
