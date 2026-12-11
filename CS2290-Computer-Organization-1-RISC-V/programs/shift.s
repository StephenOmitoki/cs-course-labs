.data

x: .byte 0x05,0x06,0x07,0x08

.text
la t1, x
lh t2, 0(t1)
lh t3,2(t1)
sb t2,2(t1)
