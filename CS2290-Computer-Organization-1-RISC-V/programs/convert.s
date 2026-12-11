.global _start #Provide program starting address
 
_start: li  x5, 0x5D6E3A
        la  a1, hexstr #start of string
        addi a1,a1,17 #start at least significant digit
# The loop is FOR x6 = 16 TO 1 STEP -1
        li x6, 16 #16 digits to print
loop : andi x7,x5, 0xf        #mask of least significant digit
#if x7 >= 10 then go to letter
       li x28, 10 # is 0-9 or A-F
       bge x7,x28, letter
#else its a number so convert to an ASCII digit
       addi x7,x7, '0'
       j cont #goto to end if    
letter: #handle the digitSs A to F
       addi x7,x7,'A'
       addi x7,x7,-10
cont: #end if
       sb x7, 0(a1) #store ascii digit
       addi a1,a1, -1 #decrement address for next digit
       srli x5,x5,4     #shift off the digit
       
       #next W5
       addi x6,x6,-1 #step x6 by -1
       bnez x6,loop #another for loop if not done
       
#Setup the parameters to print our hex number
#and then call Linux to do it.
       li a0,1 #1 = stdout
       la a1,hexstr #string to print
       li a2,19 #length of our string
       li a7,64 #linux write systemcall
       ecall #call linux to output the string
       
 #setup the parameters to exit the program
 #and then call Linux to do it.
       li a0,0
       li a7,93
       ecall
 .data
 hexstr: .ascii "0x123456789ABCDEFG\n"                        
                               #Output is 0x00000000005D6E3A
        