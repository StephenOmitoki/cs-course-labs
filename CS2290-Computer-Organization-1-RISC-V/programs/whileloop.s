.macro print_int
       li  a7, 1
       ecall
.end_macro

.macro print_char(%char)
       li a0, %char
       li a7, 11
       ecall
.end_macro

.macro exit
       li a0, 0
       li a7, 93
       ecall
.end_macro

                     
.data 

array: .byte 1,2,3,4,5,6,7,8,9
EOA:

array1: .half -1,-2,-3,-4,-5,-6,-7,-8,-9
EOA1:

                                                               
.text
    la  t0, array #first element in array
    la  t1,  EOA   #end of array
    sub t1, t1, t0 #holds length of the array, eoa - array
    
next: beq t1, zero, endLoop
      lb a0, (t0)    #t0 holds address of the first location
      print_int
      print_char(' ')
      addi t0, t0,1 #point to the next element
      addi t1,t1, -1 #decrease counter
      j next    

endLoop:
      la t0, array1 #points to first element in array1 halfwords
      la t1, EOA1  #end of array1
      sub t1,t1,t0  #eoa1 - array1
      srli t1,t1,1 # /2 because of halfwords

next1: beq t1,zero, endLoop1
       lb a0, (t0)
       print_int
       print_char(' ')
       addi t0, t0, 1 #point to the next element
       addi t1, t1, -1 #decrease counter
       j next1

                                    
                                                                        
endLoop1:
         exit                                                                                                                                                
 
                                                                                                                                                                                                                                                                                                                                                                                         