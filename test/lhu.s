_start:
    li   t0, 200        # t0 = address of uhalf_data
    lhu  t1, 0(t0)      # Load unsigned halfword (0x7FFF = 32767)
    lhu  t2, 2(t0)      # Load unsigned halfword (0x8000 = 32768, not -32768)
    lhu  t3, 4(t0)      # Load unsigned halfword (0xFFFF = 65535, not -1)
.word 0xfeedfeed
