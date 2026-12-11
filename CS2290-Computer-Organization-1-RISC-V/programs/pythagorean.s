.data

promptA: .string "Enter a: "
promptB: .string "Enter b: "
promptC: .string "Enter c: "
msgYes:  .string "The three numbers (a,b,c) are a pythagorean triple.\n"
msgNo:   .string "The three numbers (a,b,c) are not a pythagorean triple.\n"

#space to store word ints
a:  .word 0
b:  .word 0
c:  .word 0  


# --------------------------------------------------------------------------------------------
# Macros
# --------------------------------------------------------------------------------------------

.macro print_string(%str)
    la a0, %str
    li a7, 4  #print string sys call
    ecall
.end_macro    

.macro read_int(%var)
    li  a7, 5 #read int sys call
    ecall
    la t0, %var 
    sw a0, 0(t0)  #store the read int from a0 to variable
.end_macro    

.macro print_int(%var)
    lw a0, %var
    li a7, 1 #print int sys call
    ecall
.end_macro    










.text
.global main



# ----------------------------------------------------------------------------------------
# Main Program
# ----------------------------------------------------------------------------------------

main:

 #----------------------------------------------------------------------------------------
 
read_a:
       print_string(promptA)
       read_int(a) 

read_b:
       print_string(promptB)
       read_int(b) 
                                                   #std::cin >> A >> B >> C; 
read_c:
       print_string(promptC)
       read_int(c)
       
#-----------------------------------------------------------------------------------------                                             



compute_square:
          lw t0, a   #t0 =a
          lw t1, b   #t1 =b
          
          mul t2,t0,t0   #t2 = a *a
          mul t3,t1,t1   #t3 = b*b
          
          add t4, t2, t3 #t4 = a^2 + b^2
          
          # --------------------------------
          
          lw  t5, c       #t5 =c
          mul t5, t5, t5     #t5 = c^2
          
          # --------------------------------       
          beq t4, t5, is_triple                        #if t4 == t5 jump to is_triple
          
         # if they're not equal, control flows into is not triple
  not_triple: 
          print_string(msgNo)
          j end
          
  is_triple:
          print_string(msgYes) 
          
         #controls flows automatically to end to exit the program               
       
          
                
          
          





end: li a7, 10
     ecall








