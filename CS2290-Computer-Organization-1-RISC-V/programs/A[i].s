.data
i: .word 1
j: .word 2
A: .word 0,0,0,0



.text
.global _start
_start:

la t0, i
lw t1, 0(t0)

la t0, j
lw t2, 0(t0)

la t0, A
slli t3, t1,2 
add t0, t0, t3

sw t2, 0(t0)

mv a0, t2
li a7, 1
ecall

li a7, 10
ecall

