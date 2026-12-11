.data

a: .byte 0
b: .byte 0


.text
      li a7, 5
      la t0, a
      sb a0, (t0)
      ecall
      
      # li a7, 5
       la t0, b
       sb a0, (t0)
       
       lb t2, (t0)
       la t0, a
       lb t3, (t0)
       add t2,t2,t3
       li a7, 1
       ecall