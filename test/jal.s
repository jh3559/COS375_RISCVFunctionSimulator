_start:
    li   t0, 1          # t0 = 1
    jal  ra, func       # Call function, save return address
    addi t0, t0, 100    # This should execute after func returns
    j    end            # Jump to end
func:
    addi t0, t0, 10     # t0 = 11
    jalr zero, ra, 0    # Return (jump to address in ra)
end:
.word 0xfeedfeed
