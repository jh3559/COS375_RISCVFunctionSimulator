_start:
    li   t0, 200        # t0 = address of word_data
    lw   t1, 0(t0)      # Load signed word (0x7FFFFFFF)
    lw   t2, 4(t0)      # Load signed word (0x80000000 = negative)
    lw   t3, 8(t0)      # Load signed word (0xFFFFFFFF = -1)
.word 0xfeedfeed
