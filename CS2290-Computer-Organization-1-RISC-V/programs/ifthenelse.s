
.data
x: .byte 7
y:  .byte 6    


.macro print_int(%var)
       lb a0, %var
       li a7, 1
       ecall
.end_macro       

.text
main:  lb t0, x
       lb t1, y
       blt t0,t1, else
       
       
       lb t0, y
       addi t0, t0, 1
       la t1, y
       sb t0, (t1)
       j endif



else: 
     lb t0, y
     la t1, x
     sb t0, (t1)
     
endif:     

      print_int(x)
      print_int(y)
      