_start:
    li   t0, 200        # t0 = address of uword_data
    lwu  t1, 0(t0)      # Load unsigned word (0x7FFFFFFF)
    lwu  t2, 4(t0)      # Load unsigned word (0x80000000, stays positive)
    lwu  t3, 8(t0)      # Load unsigned word (0xFFFFFFFF, not sign-extended)
.word 0xfeedfeed
