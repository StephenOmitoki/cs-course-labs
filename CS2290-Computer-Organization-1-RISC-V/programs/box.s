################################################################
# Final Assignment: Bouncing Star with 7-Segment Display
# Draws a box, places a star at user-specified coordinates,
# and moves it diagonally with collision counting
################################################################

    .data
prompt_x:   .asciz "Enter start X (0 .. 39): "
prompt_y:   .asciz "Enter start Y (0 .. 19): "
prompt_c:   .asciz "Enter maximum number of wall collisions: "

# 7-segment display patterns for digits 0-9
seg_map:
    .byte 0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F

    .text
    .globl main

# Register usage:
# s0 = current x position (0-39)
# s1 = current y position (0-19)
# s2 = collision count
# s3 = max collisions
# s4 = dx direction (+1 or -1)
# s5 = dy direction (+1 or -1)

main:
    # Initialize display
    jal draw_box
    
    # ----- Input X coordinate -----
    la   a0, prompt_x
    li   a7, 4
    ecall
    li   a7, 5
    ecall
    mv   s0, a0          # s0 = x
    
    # ----- Input Y coordinate -----
    la   a0, prompt_y
    li   a7, 4
    ecall
    li   a7, 5
    ecall
    mv   s1, a0          # s1 = y
    
    # ----- Input max collisions -----
    la   a0, prompt_c
    li   a7, 4
    ecall
    li   a7, 5
    ecall
    mv   s3, a0          # s3 = max collisions
    
    # ----- Clamp X to 0..39 -----
    li   t0, 39
    ble  s0, t0, check_x_min
    li   s0, 39          # Too high, set to max
    j    x_done
check_x_min:
    bge  s0, zero, x_done
    li   s0, 0           # Too low, set to min
x_done:
    
    # ----- Clamp Y to 0..19 -----
    li   t0, 19
    ble  s1, t0, check_y_min
    li   s1, 19          # Too high, set to max
    j    y_done
check_y_min:
    bge  s1, zero, y_done
    li   s1, 0           # Too low, set to min
y_done:
    
    # Initialize movement and collision count
    li   s4, 1           # dx = +1 (right)
    li   s5, 1           # dy = +1 (down)
    li   s2, 0           # collisions = 0
    
    # Draw initial star
    mv   a0, s1          # y
    mv   a1, s0          # x
    li   a2, 42          # '*'
    jal  scrPut
    
    # Show initial collision count (0000)
    jal  update_7seg

main_loop:
    # Calculate next position
    add  t0, s0, s4      # next_x = x + dx
    add  t1, s1, s5      # next_y = y + dy
    
    # ----- Check left wall (x = 0) -----
    bge  t0, zero, check_right
    # Hit left wall
    li   t0, 0           # Set x to 0
    neg  s4, s4          # Reverse x direction
    addi s2, s2, 1       # Increment collision count
    jal  update_7seg     # Update display
    j    check_top
    
check_right:
    # ----- Check right wall (x = 39) -----
    li   t2, 39
    ble  t0, t2, check_top
    # Hit right wall
    li   t0, 39          # Set x to 39
    neg  s4, s4          # Reverse x direction
    addi s2, s2, 1       # Increment collision count
    jal  update_7seg     # Update display
    
check_top:
    # ----- Check top wall (y = 0) -----
    bge  t1, zero, check_bottom
    # Hit top wall
    li   t1, 0           # Set y to 0
    neg  s5, s5          # Reverse y direction
    addi s2, s2, 1       # Increment collision count
    jal  update_7seg     # Update display
    j    move_star
    
check_bottom:
    # ----- Check bottom wall (y = 19) -----
    li   t2, 19
    ble  t1, t2, move_star
    # Hit bottom wall
    li   t1, 19          # Set y to 19
    neg  s5, s5          # Reverse y direction
    addi s2, s2, 1       # Increment collision count
    jal  update_7seg     # Update display

move_star:
    # ----- Erase old position -----
    mv   a0, s1          # old y
    mv   a1, s0          # old x
    li   a2, 32          # space
    jal  scrPut
    
    # ----- Update position -----
    mv   s0, t0          # x = next_x
    mv   s1, t1          # y = next_y
    
    # ----- Draw new position -----
    mv   a0, s1          # new y
    mv   a1, s0          # new x
    li   a2, 42          # '*'
    jal  scrPut
    
    # ----- Delay for visibility -----
    li   a0, 35          # 35ms delay
    li   a7, 32
    ecall
    
    # ----- Check if finished -----
    blt  s2, s3, main_loop  # Continue if collisions < max
    
    # ----- Exit program -----
    li   a7, 10
    ecall

# ================================================
# scrPut: Draw character at specified position
# a0 = row (y), a1 = column (x), a2 = character
# ================================================
scrPut:
    # Display memory starts at 0x10010000 in RARS
    # Each row is 40 bytes, each column is 1 byte
    li   t0, 40          # bytes per row
    mul  t0, a0, t0      # row offset
    add  t0, t0, a1      # add column offset
    
    # Calculate absolute address
    lui  t1, 0x10010     # Upper 20 bits of 0x10010000
    add  t1, t1, t0      # Add offset
    
    sb   a2, 0(t1)       # Store character at display memory
    ret

# ================================================
# update_7seg: Update 7-segment display with collision count
# ================================================
update_7seg:
    addi sp, sp, -24
    sw   ra, 20(sp)
    sw   s0, 16(sp)
    sw   s1, 12(sp)
    sw   s2, 8(sp)
    sw   s3, 4(sp)
    sw   s4, 0(sp)
    
    # Limit collision count to 9999 (max displayable)
    li   t0, 9999
    ble  s2, t0, count_ok
    li   s2, 9999
count_ok:
    
    # Extract individual digits
    mv   a0, s2
    jal  divmod10        # Returns: a0 = quotient, a1 = remainder
    mv   t0, a1          # units digit
    
    mv   a0, a0
    jal  divmod10
    mv   t1, a1          # tens digit
    
    mv   a0, a0
    jal  divmod10
    mv   t2, a1          # hundreds digit
    
    mv   a0, a0
    mv   t3, a0          # thousands digit
    
    # Convert digits to 7-segment patterns
    la   t4, seg_map
    
    add  t5, t4, t3
    lbu  t3, 0(t5)       # thousands pattern
    
    add  t5, t4, t2
    lbu  t2, 0(t5)       # hundreds pattern
    
    add  t5, t4, t1
    lbu  t1, 0(t5)       # tens pattern
    
    add  t5, t4, t0
    lbu  t0, 0(t5)       # units pattern
    
    # Combine into 32-bit word
    slli t3, t3, 24      # thousands to bits 24-31
    slli t2, t2, 16      # hundreds to bits 16-23
    slli t1, t1, 8       # tens to bits 8-15
    # units in bits 0-7
    
    or   t0, t0, t1      # combine units and tens
    or   t0, t0, t2      # combine with hundreds
    or   t0, t0, t3      # combine with thousands
    
    # Write to 7-segment display at 0xFFFF0008
    lui  t1, 0xFFFF0     # Upper 20 bits of 0xFFFF0000
    addi t1, t1, 8       # 0xFFFF0008
    sw   t0, 0(t1)       # Write to display
    
    # Restore registers
    lw   ra, 20(sp)
    lw   s0, 16(sp)
    lw   s1, 12(sp)
    lw   s2, 8(sp)
    lw   s3, 4(sp)
    lw   s4, 0(sp)
    addi sp, sp, 24
    ret

# ================================================
# divmod10: Divide by 10 and return quotient and remainder
# a0 = input number
# Returns: a0 = quotient, a1 = remainder
# ================================================
divmod10:
    mv   t0, a0          # copy input
    li   t1, 0           # quotient counter
    
div_loop:
    li   t2, 10
    blt  t0, t2, div_done
    addi t0, t0, -10     # subtract 10
    addi t1, t1, 1       # increment quotient
    j    div_loop
    
div_done:
    mv   a0, t1          # quotient
    mv   a1, t0          # remainder
    ret

# ================================================
# draw_box: Draw a 40x20 box in the display
# Outer walls are drawn, interior is empty
# ================================================
draw_box:
    addi sp, sp, -12
    sw   ra, 8(sp)
    sw   s0, 4(sp)
    sw   s1, 0(sp)
    
    li   s0, 0           # row counter (y)
    
row_loop:
    li   t0, 20
    beq  s0, t0, box_done
    
    li   s1, 0           # column counter (x)
    
col_loop:
    li   t0, 40
    beq  s1, t0, next_row
    
    # Determine what character to draw
    li   t1, 32          # default: space
    
    # Check if on top or bottom wall
    beqz s0, horiz_wall
    li   t0, 19
    beq  s0, t0, horiz_wall
    
    # Check if on left or right wall
    beqz s1, vert_wall
    li   t0, 39
    beq  s1, t0, vert_wall
    
    j    draw_char
    
horiz_wall:
    li   t1, 45          # '-'
    j    draw_char
    
vert_wall:
    li   t1, 124         # '|'
    
draw_char:
    mv   a0, s0          # y
    mv   a1, s1          # x
    mv   a2, t1          # character
    jal  scrPut
    
    addi s1, s1, 1       # next column
    j    col_loop
    
next_row:
    addi s0, s0, 1       # next row
    j    row_loop
    
box_done:
    lw   ra, 8(sp)
    lw   s0, 4(sp)
    lw   s1, 0(sp)
    addi sp, sp, 12
    ret