_start:
    lui  t0, 0x12345    # t0 = 0x12345000
    lui  t1, 0xABCDE    # t1 = 0xABCDE000
    addi t0, t0, 0x678  # t0 = 0x12345678
    addi t1, t1, 0x321  # t1 = 0xABCDE321
.word 0xfeedfeed
