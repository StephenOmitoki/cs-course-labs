.eqv N, 9
.data

num: .byte '9'
hello: .asciz " again!\n"
fin: .asciz "done!\n"

.text

       li t0, N
next:  beq t0, zero, done

       la a0, num
       li a7,4
       ecall
       la t1, num
       lb t2, (t1)
       addi t2,t2,-1
       sb t2, (t1)
       addi t0,t0, -1
       j next
















done: 
        la a0, fin
        li a7, 4
        ecall