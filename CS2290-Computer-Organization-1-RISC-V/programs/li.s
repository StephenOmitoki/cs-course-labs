.data

name: .space 40
prompt: .asciz "what is your name? " 

.text
      la a0, prompt
      li a7,4
      ecall


#read the name
     la   a0, name
     addi a1, zero,35
     li   a7,8
     ecall
     
    #read an int
     li   a7,5
     ecall
     
     mv a1, a0
     
     la a0, name
     
     
     li   a7,4
     ecall
     
     #print the int stored in a0 
     li   a7,1
     ecall
     