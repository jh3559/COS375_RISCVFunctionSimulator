addi t0, zero, 4        # skip one more after label to test
jalr t1, t0, target     # save return address and jump
addi t3, zero, 1        # this should be skipped
target:
addi t4, zero, 1        # this should be skipped as well
jalr t5, zero, proceed
proceed:
sub t6, t5, t1          # t6 should be 0xc  
.word 0xfeedfeed
