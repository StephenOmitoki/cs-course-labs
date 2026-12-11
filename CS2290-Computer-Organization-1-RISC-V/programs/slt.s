.data

a: .byte 100
b: .byte 112
c: .byte 45
d: .byte 12
e: .byte 46
f: .byte 46

.text

     la t1,a
     lb t0, 0(t1)
     
     la t2, b
     lb t1, 0(t2)
     
     la t3, c
     lb t2, 0(t3)
     
     la t4, d
     lb t3, 0(t4)
     
     la t5, e
     lb t4, 0(t5)
     
     la t6, f
     lb t5, 0(t6)
     
     slt a0, t3,t2
     slt a1, t0,t1
     sub a2,t5,t4
     
     seqz a2,a2
     and a0, a0,a1
     and a0, a0,a2
     
     li a7, 1
     ecall