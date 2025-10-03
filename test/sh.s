_start:
    li   t0, 200        # t0 = address of store_area
    li   t1, 0x12345678 # Load test value
    sh   t1, 0(t0)      # Store halfword (should store 0x5678)
    sh   t1, 2(t0)      # Store halfword again
    lh   t2, 0(t0)      # Load it back to verify
.word 0xfeedfeed
