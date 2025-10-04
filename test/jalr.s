addi t0, zero, 1        
jalr t1, 8(zero)        # save return address and jump
addi t0, zero, 0        # this should be skipped, t0 stays 1
jalr t3, 4(zero)
sub t5, t3, t1          # t5 should be 0x8  
.word 0xfeedfeed
