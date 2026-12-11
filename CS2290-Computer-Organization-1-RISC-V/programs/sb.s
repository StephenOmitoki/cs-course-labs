.data
val: .byte 1,2,3,4


.text
li t1,35
la a0,val
sb t1, 0(a0)
