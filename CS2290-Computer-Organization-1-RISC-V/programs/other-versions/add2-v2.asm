#
#                Franco Carlacci
#
# program prompts user for two numbers, adds them together and displays sum
#
.text
.global _start
_start:
#
#  display prompt
#
        li 		a0, 1            # file descriptor = 1 (stdout)
        la 		a1, string       # buffer
	la		t1,string
	la		t2,EOS
	sub		t1,t2,t1	
        mv 		a2, t1          # size
        li 		a7, 64           # syscall write (64)
        ecall
#
# read first integer
#
        li 		a7, 5           # syscall write (64)
        ecall      
      	mv		t3,a0
#
# display next prompt
#
        li 		a0, 1            # file descriptor = 1 (stdout)
        la 		a1, string1       # buffer
	la		t1,string1
	la		t2,EOS1
	sub		t1,t2,t1	
        mv 		a2, t1          # size
        li 		a7, 64           # syscall write (64)
        ecall  
#
#  read second integer
#       
        li 		a7, 5           # syscall write (64)
        ecall    
		
      	mv		t4,a0    
      	add 		t5,t4,t3
#
#  display last message 
#      	
        li 		a0, 1            # file descriptor = 1 (stdout)
        la 		a1,string2       # buffer
	la		t1,string2
	la		t2,EOS2
	sub		t1,t2,t1	
        mv 		a2, t1          # size
        li 		a7, 64           # syscall write (64)
        ecall  
#
# display sum
#
	mv 		a0,t5
	li		a7,1
	ecall
#
# end program
#
        li 	a0, 0            # exit code
        li 	a7, 93           # syscall exit
        ecall          
 .data 
 string:  .asciz "Enter 1st number : "
 EOS:
 
 string1:  .asciz "Enter 2st number : "
 EOS1:
 
 string2:  .asciz "Sum of two numbers is "
 EOS2:
