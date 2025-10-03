_start:
    li   t0, 200        # t0 = address of dword_data
    ld   t1, 0(t0)      # Load doubleword
    ld   t2, 8(t0)      # Load another doubleword
    ld   t3, 16(t0)     # Load third doubleword
.word 0xfeedfeed
