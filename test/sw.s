_start:
    li   t0, 200        # t0 = address of store_area
    li   t1, 0x12345678 # Load test value
    sw   t1, 0(t0)      # Store word
    sw   t1, 4(t0)      # Store word again
    lw   t2, 0(t0)      # Load it back to verify
.word 0xfeedfeed