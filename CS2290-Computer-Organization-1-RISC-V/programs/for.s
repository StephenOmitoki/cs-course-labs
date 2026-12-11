.data
y: .word 0

.text

      li   t0, 0       #initializer i =0
      li   t1, 10      # loop limit 10
      
 for: 
      bge  t0, t1, endfor #if (i >= 10) exit loop
      
      la   t3, y          #load address of y
      lw   t2, 0(t3)      #load y into t2
      addi t2, t2, 2      #y = y+2
      sw   t2,0(t3)        #store y
      
      addi t0, t0,1       #i++
      j    for 
      
           
                
endfor:   
       la t3, y       #get address of y
       lw a0, 0(t3)   #load value of y for printing
       li a7, 1        #print int
       
       ecall   
       
exit:  
       li a7, 10    #exit program
       ecall                                          

