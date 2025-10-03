_start:
    li   t0, 200        # t0 = address of byte_data
    lb   t1, 0(t0)      # Load signed byte (0x7F = 127)
    lb   t2, 1(t0)      # Load signed byte (0x80 = -128)
    lb   t3, 2(t0)      # Load signed byte (0xFF = -1)
.word 0xfeedfeed
