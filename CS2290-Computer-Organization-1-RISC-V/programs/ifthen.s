.data
x: .byte 0x23
y: .byte 0x01

.macro print_int(%var)
       lb a0, %var
       li a7, 1
       ecall
.end_macro
       
.text
      lb t0, x
      lb t1, y
     
      blt t0,t1, done
      lb t0, y
      la t1, x
      sb t0, (t1)
      
      
      
      
      
      
      
      
      
done:      
      print_int(x)
      print_int(y)