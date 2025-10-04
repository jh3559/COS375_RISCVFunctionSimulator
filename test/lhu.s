_start:
    li   t0, 200                # t0 = address of store_area
    li   t1, 0x123456789ABCDEF0 # Load test value
    sd   t1, 0(t0)              # Store doubleword
    lhu   t2, 0(t0)              # load
.word 0xfeedfeed
