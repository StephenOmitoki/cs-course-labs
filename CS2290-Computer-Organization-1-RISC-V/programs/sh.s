.data
val: .byte 1
.align 1
     .byte 2,3,4
.text 
      li t1,35
      la a0, val
      sh t1, 1(a0)     