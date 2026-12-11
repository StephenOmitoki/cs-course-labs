.data
arr: .word 5,10,15,20


.text

li t1, 0   #i=2
la t3, arr #base address of arr
slli t2, t1, 2   #t2 = i*4
add t4, t3,t2
lw a0, 0(t4)
li a7, 1
ecall