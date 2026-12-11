.data
a: .word 2
b: .word 3
c: .word 4



.text

la t0, a
lw t1, 0(t0)

la t0, b
lw t2, 0(t0)

la t0, c
lw t3, 0(t0)

add t1, t2, t3

mv a0, t1
li a7, 1
ecall

li a7, 10
ecall



