.text
.global _start
_start:
       li a0,1          #file descriptor = 1 (stdout)
       la a1, string    #buffer
       li a2, 15        #size (It prints just Hello World!!! , i can set it to 30 and it would print Hello World!!!)
       li a7, 64        #syscall write (64)
       ecall
       
       li a0, 0           #exit code
       li a7, 93          #syscall exit
       ecall
       
       
.data
     string: .asciz "Hello World!!! \nBye World!!! \n"       
       