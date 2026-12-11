.data

#.align 0

aa: .byte 0x11
bb: .half 0x22
cc: .byte 0x33
dd: .word 0x44




.text

lb t0, aa
lh t1, bb
lb t2, cc
lw t3, dd