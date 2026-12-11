.data

x: .byte 0
y: .byte 0


.text
       la t1, x
       lb t0, 0(t1)
       li t2, 10
       
       bne t0, t2, endif_1
       li t0, 5
       sb t0, 0(t1)

       la t1, y
       lb t0, 0(t1)
       li t2, 20
       bne t0, t2, endif_2
       sb zero, 0(t1)
       
endif_2:
       li t0, 45
       sb t0, 0(t1)       

       
              
                     
endif_1:                                   
       la t1, x
       lb a0, 0(t1)
       li a7, 1
       ecall
       
exit:
       li a7, 10
       ecall       