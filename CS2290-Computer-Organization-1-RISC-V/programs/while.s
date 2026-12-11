.data

y: .word 0

.text
          li t0, 0
          li t1, 20

while:   
          bgeu t0,t1, end_while
          
          la t3, y
          lw t2, 0(t3)
          
          addi t2, t2, 3
          sw   t2, 0(t3)
          
          addi t0, t0, 1
          
                    

end_while: 

         la t3, y
         lw a0, 0(t3)
         li a7, 1
         
         ecall
         
exit:    li a7, 10
         ecall         
                                                                                         