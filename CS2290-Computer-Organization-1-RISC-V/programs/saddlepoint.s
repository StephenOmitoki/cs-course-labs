#####################################################################################################
# Program: Saddle Point 
# Description: Displays an 8×8 matrix of integers, finds and prints all the saddle points.
# Author: Stephen Omitoki 
#####################################################################################################

.data
matrix:     .word   1,  5,  6,  7,  -1,  9, 10, 11
            .word   5,  2,  3,  4,   0,  6,  7,  8
            .word  -1,  2,  3,  4,  -5,  6,  7,  8
            .word  -2,  2,  3,  4,  -5,  6,  7,  8
            .word  -3,  2,  3,  4,  -5,  6,  7,  8
            .word  -4,  2,  3,  4,  -5,  6,  7,  8
            .word  -5,  2,  3,  4,  -5,  6,  7,  8
            .word  -6,  2,  3,  4,  -5,  6,  7,  8   # 8×8 matrix initialized with integers
            
            
            
matrix2:    .word   1,  5,  6,  7,  10,  9, 10, 11
            .word  -5,  2,  3,  4,   9,  6,  7,  8	
            .word  -6,  2,  3,  4,  10,  6,  7,  8
            .word  -7,  2,  3,  4,  10,  6,  7,  8
            .word  -8,  2,  3,  4,  10,  6,  7,  8
            .word  -9,  2,  3,  4,  10,  6,  7,  8
            .word  -10,  2,  3,  4,  10,  6,  7, 8 
            .word  -11,  2,  3,  4,  10,  6,  7, 8
     

matrix_msg: .asciz "The matrix:\n"                   # message before displaying matrix
tab:        .asciz "\t"                              # tab space between elements
newline:    .asciz "\n"                              # new line for matrix rows
saddle_msg: .asciz "\nSaddle points at:\n"           # message before displaying saddle points
done_msg:   .asciz "done.\n"                         # program completion message

.eqv MATRIX_SIZE, 8                                  # constant for number of rows/columns
.eqv WORD_SIZE, 4                                    # each element = 4 bytes

#-----------------------------------------------------------------------------------------------------
.macro print_string(%str)
    la a0, %str                                      # load address of string into a0
    li a7, 4                                         # system call code to print string
    ecall                                            # print string
.end_macro

.macro print_int_reg(%reg)
    mv a0, %reg                                      # move integer to a0
    li a7, 1                                         # system call code to print integer
    ecall                                            # print integer
.end_macro

.macro push(%reg)
    addi sp, sp, -4                                  # move stack pointer down 4 bytes
    sw %reg, 0(sp)                                   # save register on stack
.end_macro

.macro pop(%reg)
    lw %reg, 0(sp)                                   # load saved value from stack
    addi sp, sp, 4                                   # move stack pointer up 4 bytes
.end_macro

#-----------------------------------------------------------------------------------------------------
# matrix_element_addr(base, i, j, dest)
# Calculates address of element at M[i][j]
# dest = base + ((MATRIX_SIZE * i) + j) * WORD_SIZE
#-----------------------------------------------------------------------------------------------------
.macro matrix_element_addr(%base, %i, %j, %dest)
    li %dest, MATRIX_SIZE                            # load matrix size
    mul %dest, %dest, %i                             # MATRIX_SIZE * i
    add %dest, %dest, %j                             # + j
    slli %dest, %dest, 2                             # * 4 bytes per element
    add %dest, %dest, %base                          # add base address
.end_macro

#-----------------------------------------------------------------------------------------------------
.text
.globl main

main:
    print_string(matrix_msg)                         # print "The matrix:"
    la a0, matrix2                                   # load base address of matrix
    jal ra, print_matrix                             # call subroutine to print matrix

    print_string(saddle_msg)                         # print "Saddle points at:"

    la s0, matrix2                                   # s0 = base address of matrix
    li s1, MATRIX_SIZE                               # s1 = 8 (matrix size)
    li s2, 0                                         # s2 = row index = 0

#-----------------------------------------------------------------------------------------------------
# Case 1: find smallest in row and check if it's largest in its column
#-----------------------------------------------------------------------------------------------------
main_case_loop:
    bge s2, s1, main_case_done                       # if row index >= 8, jump to next case

    mv a0, s0                                        # base address
    mv a1, s2                                        # current row
    mv a2, s1                                        # matrix size
    jal ra, findSmallRow                             # call to find smallest element in row
    mv s4, a0                                        # save column index of smallest value

    matrix_element_addr(s0, s2, s4, t2)              # compute address of M[i][col]
    lw t3, 0(t2)                                     # load value M[i][col] into t3

    mv a0, s0                                        # base address
    mv a1, s4                                        # column
    mv a2, s1                                        # size
    mv a3, t3                                        # candidate value
    jal ra, isLargestInCol                           # check if it's largest in its column

    beqz a0, main_case_continue1                     # if not largest, skip to next row

    li a0, 40                                        # '('
    li a7, 11
    ecall
    print_int_reg(s2)                                # print row index
    li a0, 44                                        # ',' 
    li a7, 11
    ecall
    print_int_reg(s4)                                # print column index
    li a0, 41                                        # ')' 
    li a7, 11
    ecall
    li a0, 10                                        # '\n'
    li a7, 11
    ecall

main_case_continue1:
    addi s2, s2, 1                                   # move to next row
    j main_case_loop                                 # repeat for next row

main_case_done:
#-----------------------------------------------------------------------------------------------------
# Case 2: find largest in row and check if it's smallest in its column
#-----------------------------------------------------------------------------------------------------
    li s2, 0                                         # reset row index to 0

case2_loop:
    bge s2, s1, case2_done                           # if row index >= 8, done

    mv a0, s0                                        # base address
    mv a1, s2                                        # current row
    mv a2, s1                                        # size
    jal ra, findLargeRow                             # find column index of largest element
    mv s4, a0                                        # save candidate column

    matrix_element_addr(s0, s2, s4, t2)              # compute address of M[i][col]
    lw t3, 0(t2)                                     # load candidate value

    mv a0, s0
    mv a1, s4
    mv a2, s1
    mv a3, t3
    jal ra, isSmallestInCol                          # check if it's smallest in column

    beqz a0, case2_continue                          # if not smallest, skip to next row

    li a0, 40                                         #"("
    li a7, 11
    ecall
    print_int_reg(s2)
    li a0, 44                                        #  ","
    li a7, 11
    ecall
    print_int_reg(s4)
    li a0, 41                                         #  ")"
    li a7, 11
    ecall
    li a0, 10                                        #'\n'
    li a7, 11
    ecall

case2_continue:
    addi s2, s2, 1                                   # next row
    j case2_loop

case2_done:
    print_string(done_msg)                           # print "done."
    li a7, 10                                        # exit syscall
    ecall

#-----------------------------------------------------------------------------------------------------
# findSmallRow: returns column index of smallest element in given row
#-----------------------------------------------------------------------------------------------------
findSmallRow:
    push(ra)
    push(s0)
    push(s1)
    push(s2)

    mv s0, a0                                        # base
    mv s1, a1                                        # row
    mv s2, a2                                        # size

    li t0, 0                                         # minCol = 0
    matrix_element_addr(s0, s1, zero, t2)            # address of M[i][0]
    lw t3, 0(t2)                                     # load M[i][0] into t3 (initial min)

    li t4, 1                                         # j = 1
fsr_loop:
    bge t4, s2, fsr_done                             # if j >= size, done
    matrix_element_addr(s0, s1, t4, t5)              # address of M[i][j]
    lw t6, 0(t5)                                     # load value
    bge t6, t3, fsr_skip                             # if current >= min, skip
    mv t0, t4                                        # update min column
    mv t3, t6                                        # update min value
fsr_skip:
    addi t4, t4, 1                                   # j++
    j fsr_loop

fsr_done:
    mv a0, t0                                        # return column index

    pop(s2)
    pop(s1)
    pop(s0)
    pop(ra)
    ret

#-----------------------------------------------------------------------------------------------------
# findLargeRow: returns column index of largest element in row
#-----------------------------------------------------------------------------------------------------
findLargeRow:
    push(ra)
    push(s0)
    push(s1)
    push(s2)

    mv s0, a0
    mv s1, a1
    mv s2, a2

    li t0, 0                                         # maxCol = 0
    matrix_element_addr(s0, s1, zero, t2)            # address of M[i][0]
    lw t3, 0(t2)                                     # load initial max value

    li t4, 1
flr_loop:
    bge t4, s2, flr_done
    matrix_element_addr(s0, s1, t4, t5)
    lw t6, 0(t5)
    ble t6, t3, flr_skip                             # if current <= max, skip
    mv t0, t4                                        # update maxCol
    mv t3, t6                                        # update max value
flr_skip:
    addi t4, t4, 1
    j flr_loop

flr_done:
    mv a0, t0

    pop(s2)
    pop(s1)
    pop(s0)
    pop(ra)
    ret

#-----------------------------------------------------------------------------------------------------
# isLargestInCol: checks if value (a3) is >= all values in column
#-----------------------------------------------------------------------------------------------------
isLargestInCol:
    push(ra)
    push(s0)
    push(s1)
    push(s2)
    push(s3)

    mv s0, a0
    mv s1, a1
    mv s2, a2
    mv s3, a3

    li t0, 0
ilg_loop:
    bge t0, s2, ilg_done
    matrix_element_addr(s0, t0, s1, t1)
    lw t2, 0(t1)
    blt t2, s3, ilg_ok                              # if t2 < cand, ok
    beq t2, s3, ilg_ok                              # if t2 == cand, ok
    bgt t2, s3, ilg_fail                            # if t2 > cand, fail
ilg_ok:
    addi t0, t0, 1
    j ilg_loop

ilg_fail:
    li a0, 0
    j ilg_return

ilg_done:
    li a0, 1

ilg_return:
    pop(s3)
    pop(s2)
    pop(s1)
    pop(s0)
    pop(ra)
    ret

#-----------------------------------------------------------------------------------------------------
# isSmallestInCol: checks if value (a3) is <= all values in column
#-----------------------------------------------------------------------------------------------------
isSmallestInCol:
    push(ra)
    push(s0)
    push(s1)
    push(s2)
    push(s3)

    mv s0, a0
    mv s1, a1
    mv s2, a2
    mv s3, a3

    li t0, 0
isc_loop:
    bge t0, s2, isc_done
    matrix_element_addr(s0, t0, s1, t1)
    lw t2, 0(t1)
    bgt t2, s3, isc_ok                              # if t2 > cand, ok
    beq t2, s3, isc_ok                              # equal, ok
    blt t2, s3, isc_fail                            # if t2 < cand, fail
isc_ok:
    addi t0, t0, 1
    j isc_loop

isc_fail:
    li a0, 0
    j isc_return

isc_done:
    li a0, 1

isc_return:
    pop(s3)
    pop(s2)
    pop(s1)
    pop(s0)
    pop(ra)
    ret

#-----------------------------------------------------------------------------------------------------
# print_matrix: prints all matrix elements row by row
#-----------------------------------------------------------------------------------------------------
print_matrix:
    push(ra)
    push(s0)
    push(s1)
    push(s2)

    mv s0, a0                                        # base
    li s1, MATRIX_SIZE                               # number of rows

    li s2, 0                                         # i = 0
pmo_outer:
    bge s2, s1, pmo_done                             # if i >= size, done
    li t0, 0                                         # j = 0
pmi_inner:
    bge t0, s1, pmi_done                             # if j >= size, new row
    matrix_element_addr(s0, s2, t0, t1)              # compute address
    lw a0, 0(t1)                                     # load element
    li a7, 1
    ecall                                            # print integer
    print_string(tab)                                # print tab space
    addi t0, t0, 1                                   # j++
    j pmi_inner
pmi_done:
    print_string(newline)                            # move to next line
    addi s2, s2, 1                                   # i++
    j pmo_outer
pmo_done:
    pop(s2)
    pop(s1)
    pop(s0)
    pop(ra)
    ret
