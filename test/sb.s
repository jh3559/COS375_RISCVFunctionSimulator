_start:
    li   t0, 200        # t0 = address of store_area
    li   t1, 0x12345678 # Load test value
    sb   t1, 0(t0)      # Store byte (should store 0x78)
    sb   t1, 1(t0)      # Store byte again
    lb   t2, 0(t0)      # Load it back to verify
.word 0xfeedfeed
