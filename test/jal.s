addi t0, zero, 1
jal t2, 8               # save return address in t2
addi t0, zero, 0        # should be skipped so t0 stays 1
addi t1, zero, 2        # t1 = 2, should update if jump right
jal t3, 4               # doesn't jump but save addr
sub t4, t3, t2          # difference should be 12
.word 0xfeedfeed
