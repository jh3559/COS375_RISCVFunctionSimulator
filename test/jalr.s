_start:
    li   t0, 5          # t0 = 5
    la   t1, target     # Load address of target
    jalr ra, t1, 0      # Jump to target, save return address
    addi t0, t0, 100    # Should not execute yet
    j    end
target:
    addi t0, t0, 20     # t0 = 25
    jalr zero, ra, 0    # Return
end:
.word 0xfeedfeed
