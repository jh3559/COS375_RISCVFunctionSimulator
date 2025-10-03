_start:
    li   t0, 200        # t0 = address of ubyte_data
    lbu  t1, 0(t0)      # Load unsigned byte (0x7F = 127)
    lbu  t2, 1(t0)      # Load unsigned byte (0x80 = 128, not -128)
    lbu  t3, 2(t0)      # Load unsigned byte (0xFF = 255, not -1)
.word 0xfeedfeed
