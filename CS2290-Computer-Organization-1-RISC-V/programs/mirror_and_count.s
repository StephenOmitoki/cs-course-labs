###########################################################
# Program: mirror_and_count.s (Stackless version)
# Description:
#   Reads N (1-20)
#   Reads N array values
#   Reads Num
#   Calls func(arr, N, Num) which:
#        counts occurrences of Num
#        replaces a[i] with (Num - a[i])
#   Prints count and modified array
# Author: Stephen Omitoki
###########################################################

.data
.align 2

# -------------------------------
# Array
# -------------------------------
arr: .word 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0  # 20 words

# -------------------------------
# Messages
# -------------------------------
msg_howmany: .asciz "How many values? "
msg_badN:    .asciz "N must be between 1 and 20\n"
msg_value:   .asciz "Value: "
msg_num:     .asciz "Enter integer: "
msg_outA:    .asciz "The number "
msg_outB:    .asciz " appeared "
msg_outC:    .asciz " times in the array\n"
msg_mod:     .asciz "modified array -> "
space:       .asciz " "
newline:     .asciz "\n"

.eqv MAX, 20

###########################################################
# Macros
###########################################################
.macro print_string %label
    la a0, %label
    li a7, 4
    ecall
.end_macro

.macro print_int %reg
    mv a0, %reg
    li a7, 1
    ecall
.end_macro

.macro read_int %dest
    li a7, 5
    ecall
    mv %dest, a0
.end_macro

###########################################################
# func(a0=array, a1=N, a2=Num) -> returns count in a0
# Stackless version
###########################################################
.text
func:
    li t0, 0        # i = 0
    li t1, 0        # count = 0

func_loop:
    bge t0, a1, func_done    # i >= N ?

    slli t2, t0, 2
    add  t3, a0, t2          # address of arr[i]
    lw   t4, 0(t3)           # a[i]

    beq  t4, a2, addcount
    j    do_mirror

addcount:
    addi t1, t1, 1

do_mirror:
    sub  t5, a2, t4          # Num - a[i]
    sw   t5, 0(t3)

    addi t0, t0, 1
    j func_loop

func_done:
    mv a0, t1                 # return count
    ret

###########################################################
# main
###########################################################
.globl main
main:
    ###########################################################
    # Read N
    ###########################################################
readN:
    print_string msg_howmany
    read_int t0
    li t1, 1
    blt t0, t1, badN
    li t1, MAX
    bgt t0, t1, badN
    j goodN

badN:
    print_string msg_badN
    j readN

goodN:
    mv s0, t0        # s0 = N

    ###########################################################
    # Read array values
    ###########################################################
    li t2, 0
readVals:
    bge t2, s0, doneVals
    print_string msg_value
    read_int a0
    la t3, arr
    slli t4, t2, 2
    add t3, t3, t4
    sw a0, 0(t3)
    addi t2, t2, 1
    j readVals
doneVals:

    ###########################################################
    # Read Num
    ###########################################################
    print_string msg_num
    read_int s1        # Num

    ###########################################################
    # Call func(arr, N, Num)
    ###########################################################
    la a0, arr
    mv a1, s0
    mv a2, s1
    jal ra, func
    mv s2, a0         # s2 = count

    ###########################################################
    # Print: "The number X appeared Y times..."
    ###########################################################
    print_string msg_outA
    print_int s1       # Num
    print_string msg_outB
    print_int s2       # count
    print_string msg_outC

    ###########################################################
    # Print modified array
    ###########################################################
    print_string msg_mod
    li t0, 0
printLoop:
    bge t0, s0, printDone
    la t1, arr
    slli t2, t0, 2
    add t1, t1, t2
    lw a0, 0(t1)
    print_int a0
    print_string space
    addi t0, t0, 1
    j printLoop
printDone:
    print_string newline

    ###########################################################
    # Exit
    ###########################################################
    li a7, 10
    ecall
