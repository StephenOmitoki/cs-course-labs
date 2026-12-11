.data
packed: .word 0
unpacked: .byte 0xA,0xB,0xC,0xD

.text
      li t1,4
      li t2,5
      xor t1,t1,t2
      xor t2,t1,t2
      xor t1,t1,t2
      
      li t3, 0xFF
      slli t3,t3,8
      ori t3,t3,0xAA
      slli t3,t3,8
      ori t3,t3,0xBB
      
      li t4, 0xA
      andi t5,t4,1
      