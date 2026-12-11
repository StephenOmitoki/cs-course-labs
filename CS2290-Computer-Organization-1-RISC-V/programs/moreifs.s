.data
x: .byte 11
y: .byte 2

.macro print_int(%var)
       lb a0, %var
       li a7, 1
       ecall
.end_macro

.text
     lb t0, x
     li t1, 10
     
     blt t0,t1 exit
     
     lb t0, y
     li t1, 20
     
     bge t0,t1 exit
     lb t0, x
     la t1, y
     sb t0, (t1)
     
                   
                                            
  
       
            
                 
                      
                           
                                
                                     
                                          
                                               
                                                    
exit: 
     print_int(x)
     print_int(y)                                                              