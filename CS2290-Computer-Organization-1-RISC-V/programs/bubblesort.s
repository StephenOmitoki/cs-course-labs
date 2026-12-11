###########################################################
# Program: Bubble Sort
# Description: Reads N (2 <= N <= 20), accepts N integers,
#              sorts them from smallest to largest using Bubble Sort, and displays the result.
# Author: Stephen Omitoki
###########################################################

.eqv MIN, 2     #lowerlimit
.eqv MAX, 20    #upperlimit

.data
promptN:      .string "Enter a value for N : "
errorMsg:     .string "Sorry, N must be >= "
andMsg:       .string " and <= "
tryAgainMsg:  .string ", Try again.\n"
promptNum:    .string "\nEnter number\n"
numLabel:     .string " : "
sortedMsg:    .string "\nThe sorted array is:\n\n"
doneMsg:      .string "\ndone!\n"

.align 2
arr:          .space 80 #20 words upperlimit x 4 bytes
N:            .word 0 #4 bytes for the value of N

#------------------------------------------------------------------------------------------------------
.macro print_string(%str)
    la a0, %str
    li a7, 4
    ecall
.end_macro

.macro read_int(%var)
    li a7, 5
    ecall                          #macros to print a string to the console, read an int
                                   #from the console, and print an int to the console
    la t0, %var                              
    sw a0, 0(t0)
.end_macro

.macro print_int(%var)
    lw a0, %var
    li a7, 1
    ecall
.end_macro
#-----------------------------------------------------------------------------------------------------
.text
.globl main

main:

read_N:
    print_string(promptN)                 #Enter a value for N
    read_int(N)                           #read N number of values
    lw t0, N                              #load N into t0
    

    li t1, MIN                            #load 2 into t1
    blt t0, t1, invalid_N                 #invalid if n < 2
    li t1, MAX                            #load 20 into t1
    bgt t0, t1, invalid_N                 #invalid if n > 2

    la t1, N                              #load address of N to t1
    sw t0, 0(t1)                          #store N from t0 into t1
    j read_numbers                        #jump to read numbers if input validation is fine

invalid_N:
    print_string(errorMsg)                #Sorry, N must be >=
    li a0, MIN                            #2
    li a7, 1                              
    ecall
    print_string(andMsg)                  #and <=
    li a0, MAX                            #20
    li a7, 1
    ecall
    print_string(tryAgainMsg)              #Try again.
    j read_N                              # jump to prompt input again    

read_numbers:
    la s0, arr                            #load address of array into s0
    lw s1, N                              #load address of N into s1
    li t0, 0                              # initialize counter t0 to 0
    print_string(promptNum)               #Enter number

read_loop:
    bge t0, s1, call_sort                 # branch to call bubblesort if counter >= N 

    mv a0, t0                             #move current index to a0
    li a7, 1
    ecall                                 #print current index
    print_string(numLabel)                # :

    li a7, 5                              # read next int
    ecall
    
    slli t1, t0, 2                        #multiply current index by 4bytes and store the result in t1
    add t2, s0, t1                        #t2= base address + t1
    sw a0, 0(t2)                          #store the word from t2 into a0 

    addi t0, t0, 1                        #increase counter by 1 and move to the next index
    j read_loop                           #read next number

call_sort:
    jal ra, bubble_sort                   #sort numbers

print_sorted:
    print_string(sortedMsg)               #The sorted array is:
    lw s1, N                              #load number of elements into s1
    la s0, arr                            #load base address of array into s1
    li t0, 0                              # initialize counter t0 to 0

print_loop:
    bge t0, s1, done                     #counter > number of elements, done and exit

    slli t1, t0, 2                       #multiply current index by 4bytes and store the result in t1
    add t2, s0, t1                       #t2= base address + t1
    lw a0, 0(t2)                         #load current array element into t2
    
    li a7, 1                             #print current element
    ecall 

    li a7, 11                            #print char
    li a0, 32                            #space
    ecall

    addi t0, t0, 1                      #increase counter by 1 and move to the next index 
    j print_loop                        #jump back to print next element

done:
    print_string(doneMsg)               #done!
    li a7, 10                           #exit
    ecall

bubble_sort:
    lw s1, N                            #load number of elements
    addi s2, s1, -1                     #s2 = N-1 for outer loop limit
    la s0, arr                          #load base adress of array

outer_loop:
    blez s2, ret_point                  # branch to return point if s2 <=0
    li t0, 0                            # reset t0 =0

inner_loop:
    bge t0, s2, next_outer              # if t0 >= s2, go to next_outer

    slli t1, t0, 2                     #t1= index *4 
    add t2, s0, t1                     #t2= base address + t1
    
    lw t3, 0(t2)                       #t3 holds arr[i]  
    lw t4, 4(t2)                       #t4 holds arr[i+1]

    ble t3, t4, skip_swap              #if arr[i] <= arr[i+1], skip swap
#-----------------------------------------------------------------------------------------------------
    xor t3, t3, t4
    xor t4, t3, t4                     #else swap arr[i] and arr[i+1]
    xor t3, t3, t4
#-----------------------------------------------------------------------------------------------------
    sw t3, 0(t2)                      #store t3 in t2               
    sw t4, 4(t2)                      #store t4 in next word location in t2 (t2+4)               

skip_swap:
    addi t0, t0, 1                    #move to next pair
    j inner_loop                      #continue inner loop

next_outer:
    addi s2, s2, -1                  #reduce outer loop limit by 1  
    j outer_loop                     # jump to outer loop to repeat until s2 <= 0

ret_point:                           #return to caller
    ret
