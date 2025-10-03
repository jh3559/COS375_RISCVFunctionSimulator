_start:
    auipc t0, 0         # t0 = current PC
    auipc t1, 1         # t1 = PC + 0x1000
    auipc t2, 0x12345   # t2 = PC + 0x12345000
    sub   t3, t1, t0    # t3 = 0x1004 (difference)
.word 0xfeedfeed
