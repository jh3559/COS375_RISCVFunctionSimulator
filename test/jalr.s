addi t0, zero, 1
addi t1, zero, 4       
jalr t2, 5(t1)          # save return address and jump (5 to see rounding)
addi t0, zero, 0        # this should be skipped, t0 stays 1
jalr t3, 4(zero)        # doesn't do anything
sub t4, t3, t2          # t4 should be 0x8  
.word 0xfeedfeed
