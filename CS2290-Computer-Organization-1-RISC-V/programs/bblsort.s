###########################################################
# Program: Bubble Sort
# Description: Reads N (2 <= N <= 20), accepts N integers,
#              sorts them using Bubble Sort, and displays the result.
# Author: Stephen Omitoki
###########################################################

.eqv MIN, 2
.eqv MAX, 20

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
arr:          .space 80      # 20 words x 4 bytes
N:            .word 0

# --------------------------------------------------------------------------------------------
# Macros
# --------------------------------------------------------------------------------------------
.macro print_string(%str)
    la a0, %str
    li a7, 4
    ecall
.end_macro

.macro read_int(%var)
    li a7, 5
    ecall
    la t0, %var
    sw a0, 0(t0)
.end_macro

.macro print_int(%var)
    lw a0, %var
    li a7, 1
    ecall
.end_macro

# --------------------------------------------------------------------------------------------
.text
.globl main

main:

# ---------------- Read N ----------------
read_N:
    print_string(promptN)
    li a7, 5
    ecall
    mv t0, a0

    li t1, MIN
    blt t0, t1, invalid_N
    li t1, MAX
    bgt t0, t1, invalid_N

    la t1, N
    sw t0, 0(t1)
    j read_numbers

invalid_N:
    print_string(errorMsg)
    li a0, MIN
    li a7, 1
    ecall
    print_string(andMsg)
    li a0, MAX
    li a7, 1
    ecall
    print_string(tryAgainMsg)
    j read_N

# ---------------- Read numbers ----------------
read_numbers:
    la s0, arr           # s0 points to array start (use saved register)
    lw s1, N             # s1 = N (use saved register)
    li t0, 0             # t0 = counter
    print_string(promptNum)

read_loop:
    bge t0, s1, sort_array

    mv a0, t0
    li a7, 1
    ecall
    print_string(numLabel)

    li a7, 5
    ecall
    
    
    slli t1, t0, 2       # t1 = counter * 4
    add t2, s0, t1       # t2 = arr + offset
    sw a0, 0(t2)         # store number at calculated address

    addi t0, t0, 1
    j read_loop

# ---------------- Bubble Sort ----------------
sort_array:
    lw s1, N             # s1 = N
    addi s2, s1, -1      # s2 = outer loop limit i = N-1
    la s0, arr           # s0 = array base address

outer_loop:
    blez s2, print_sorted  # if i <= 0, sorting done
    li t0, 0             # t0 = j = 0

inner_loop:
    bge t0, s2, next_outer  # if j >= i, end inner loop

    # Calculate address of A[j] and A[j+1]
    slli t1, t0, 2       # t1 = j * 4
    add t2, s0, t1       # t2 = &A[j]
    
    lw t3, 0(t2)         # t3 = A[j]
    lw t4, 4(t2)         # t4 = A[j+1]

    ble t3, t4, skip_swap  # if A[j] <= A[j+1], skip swap

    # Swap A[j] and A[j+1]
    sw t4, 0(t2)         # A[j] = old A[j+1]
    sw t3, 4(t2)         # A[j+1] = old A[j]

skip_swap:
    addi t0, t0, 1       # j++
    j inner_loop

next_outer:
    addi s2, s2, -1      # i--
    j outer_loop

# ---------------- Print sorted array ----------------
print_sorted:
    print_string(sortedMsg)
    lw s1, N
    la s0, arr
    li t0, 0

print_loop:
    bge t0, s1, done

    
    slli t1, t0, 2
    add t2, s0, t1
    lw a0, 0(t2)
    
    li a7, 1
    ecall

    # print space
    li a7, 11
    li a0, 32
    ecall

    addi t0, t0, 1
    j print_loop

# ---------------- Done ----------------
done:
    print_string(doneMsg)
    li a7, 10
    ecall

