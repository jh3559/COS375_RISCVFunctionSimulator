_start:
    li   t0, 200        # t0 = address of store_area
    li   t1, 0x123456789ABCDEF0  # Load test value (may use multiple instructions)
    sd   t1, 0(t0)      # Store doubleword
    sd   t1, 8(t0)      # Store doubleword again
    ld   t2, 0(t0)      # Load it back to verify
.word 0xfeedfeed
