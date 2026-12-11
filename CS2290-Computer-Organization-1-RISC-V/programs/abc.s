.data
buffer:   .ascii "hello "
buffer1:  .byte 0,0,0,0,0
buffer2:  .ascii " how are you "
          .byte 0

.text 
      li a0,0
      la a1, buffer
      li a2,10
      li a7, 63
      ecall
      addi a0,a0,-1
      add a1,a1,a0
      sb zero, (a1)
      
      la a0, buffer
      li a7, 4
      ecall