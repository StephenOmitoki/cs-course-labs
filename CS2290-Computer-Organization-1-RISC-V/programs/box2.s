.eqv TCR,0xFFFF0008
.eqv TDR,0xFFFF000C
.eqv SEVEN_SEG,0xFFFF0010
.eqv N,36
.eqv delay,200000

.data

prompt_X: .asciz "Enter a value for X coordinate (0-34): "
prompt_Y: .asciz "Enter a value for Y coordinate (0-13): "
prompt_collision: .asciz "Enter a value for maximum number of wall collisions: "

board:
#                    1         2         3
#           12345678901234567890123456789012345
    .ascii "-----------------------------------\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"     
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "|                                 |\n"
    .ascii "-----------------------------------\n"     
    .byte  0


# -------------------------------------------------
# macros 
# -------------------------------------------------

.macro printString(%label)
    la a0, %label
    li a7,4
    ecall
.end_macro

.macro readInt
    li a7,5
    ecall
.end_macro

.macro push(%reg)
    addi sp,sp,-4
    sw %reg,(sp)
.end_macro

.macro pop(%reg)
    lw %reg,(sp)
    addi sp,sp,4
.end_macro

.macro drawBoard(%boardLabel)
    la t2, %boardLabel
poll:   
    lb t1,TCR
    andi t1,t1,1
    beqz t1,poll
    lb t1,(t2)
    beqz t1,done_draw
    li t3,TDR
    sw t1,(t3)
    addi t2,t2,1
    j poll
done_draw:
.end_macro

.macro OFFSET(%row,%col,%base,%off)
    li      t0, N              # row length in bytes (36)
    mul     t0, %row, t0       # t0 = row * N
    add     t0, t0, %col       # t0 = row * N + col
    la      %off, %base        # %off = &board
    add     %off, %off, t0     # %off = &board + index
.end_macro

.macro SCR_PUT(%row,%col,%val,%base)
    OFFSET(%row,%col,%base,t1)
    sb  %val,0(t1)
.end_macro  

.macro CLR_SCR
    li  t0,TDR
    li  t1,12
    sw  t1,(t0)
.end_macro 

.macro UPDATE_SEVEN_SEG(%collisions)
    li t0, SEVEN_SEG
    sw %collisions, (t0)
.end_macro


.text
    # First draw empty board
    drawBoard(board)

    # Get user inputs
    printString(prompt_X)
    readInt
    push(a0)        # X

    printString(prompt_Y)
    readInt
    push(a0)        # Y

    printString(prompt_collision)
    readInt
    push(a0)        # max collisions

getValues:
    pop(a1)         # a1 = max number of collisions
    pop(a2)         # a2 = Y coordinate / col
    pop(a3)         # a3 = X coordinate / row
    
    mv s0,a1        # s0 holds remaining collisions
    li s3,0         # s3 = current collision count
    
    # Initialize 7-segment display to 0
    UPDATE_SEVEN_SEG(s3)
    
    # Initial direction: diagonally down-right
    li s1,1         # dRow = +1
    li s2,1         # dCol = +1
    
    # Draw initial star
    li a0,'*'
    SCR_PUT(a3,a2,a0,board)
    
main_loop:
    CLR_SCR
    drawBoard(board)
    
    # delay
    li t6,delay
delay_loop:
    addi t6,t6,-1
    bnez t6, delay_loop
    
    # Erase star from current position in board memory
    li a0, ' '
    SCR_PUT(a3,a2,a0,board)
    
    # ---------------------------------------
    # 1) Compute tentative new position
    # ---------------------------------------
    add t2,a3,s1        # t2 = newRow (Y)
    add t3,a2,s2        # t3 = newCol (X)
    
    # ---------------------------------------
    # 2) Check vertical bounds: Y in [1,12]
    #    If it would go below 1 or above 12,
    #    flip vertical direction and count collision.
    # ---------------------------------------
    li t4,1
    blt t2,t4,bounce_row        # newRow < 1   bounce
    li t5,12
    bgt t2,t5,bounce_row        # newRow > 12  bounce
    j check_col
    
bounce_row:
    sub s1,zero,s1      # dRow = -dRow
    addi s0,s0,-1       # decrement remaining collisions
    addi s3,s3,1        # increment collision count
    
    # Update 7-segment display
    UPDATE_SEVEN_SEG(s3)
    
    add t2,a3,s1        # recompute newRow (now back inside [1,12])

# ---------------------------------------
# 3) Check horizontal bounds: X in [1,33]
# ---------------------------------------
check_col:
    li t4,1
    blt t3,t4,bounce_col        # newCol < 1  bounce
    li t5,33
    bgt t3,t5,bounce_col        # newCol > 33 bounce
    j apply_move
    
bounce_col:
    sub s2,zero,s2      # dCol = -dCol
    addi s0,s0,-1       # decrement remaining collisions
    addi s3,s3,1        # increment collision count
    
    # Update 7-segment display
    UPDATE_SEVEN_SEG(s3)
    
    add t3,a2,s2        # recompute newCol (now back inside [1,33])
    
# ---------------------------------------
# 4) Apply move & draw star
# ---------------------------------------
apply_move:
    mv a3,t2            # row = newRow
    mv a2,t3            # col = newCol
    
    li a0,'*'
    SCR_PUT(a3,a2,a0,board)

    beqz s0,done        # stop after using all collisions
    j main_loop

    
done:
    # Final display update
    CLR_SCR
    drawBoard(board)
    
    li a7,10
    ecall