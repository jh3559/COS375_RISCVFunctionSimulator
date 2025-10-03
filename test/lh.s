_start:
    li   t0, 200        # t0 = address of half_data
    lh   t1, 0(t0)      # Load signed halfword (0x7FFF = 32767)
    lh   t2, 2(t0)      # Load signed halfword (0x8000 = -32768)
    lh   t3, 4(t0)      # Load signed halfword (0xFFFF = -1)
.word 0xfeedfeed
