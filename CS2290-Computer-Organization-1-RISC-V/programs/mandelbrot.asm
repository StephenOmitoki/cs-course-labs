#
# program to use the bitmap display tool
#
.eqv N,512
.eqv base,0x10010000

.macro push (%reg)
	addi	sp,sp,-4
	sw		%reg,(sp)
.end_macro

.macro pop (%reg)
	lw		%reg,(sp)
	addi	sp,sp,4
.end_macro	

.macro scrPut(%i,%j,%val)
#
# macro converts row and column values to a linear offset and writes
# at that location
#
	push(t1)
	push(t2)
	push(t3)
	li 	t1,base
	mv	t2,%j
	li	t3,4
	mul	t2,t2,t3
	add 	t1,t1,t2  # t1 == base + j
	mv	t2,%i
	li	t3,4
	mul	t2,t2,t3
	li	t3,N
	mul	t2,t2,t3  # t2 = i*N
	add	t1,t1,t2
	sw	%val,0(t1)
	pop(t3)
	pop(t2)
	pop(t1)
.end_macro

# Mandelbrot renderer for 512x512 screen using scrPut(row, col, color)
# Fixed-point: Q22.10 (SCALE = 1024, FRAC_BITS = 10)
# Color: inside = black, outside = grayscale based on iteration count.
#
# Requires macro:
#   scrPut row_reg, col_reg, color_reg
#
# View window:
#   real in [-2.0, 1.0]  (range 3.0)
#   imag in [-1.5, 1.5]  (range 3.0)

    .globl main

    .eqv WIDTH,        512
    .eqv HEIGHT,       512

    .eqv SCALE,        1024        # 2^10
    .eqv FRAC_BITS,    10

    # Complex plane window:
    # real: [-2.0, 1.0] -> [-2048, 1024] in Q22.10
    # imag: [-1.5, 1.5] -> [-1536, 1536]
    .eqv BASE_REAL,    -2048       # -2.0 * SCALE
    .eqv BASE_IMAG,    -1536       # -1.5 * SCALE

    # Steps per pixel (approx):
    # step = 3.0 / (WIDTH-1) * SCALE = 3 * 1024 / 511 ? 6.01
    .eqv STEP_REAL,    6
    .eqv STEP_IMAG,    6

    .eqv MAX_ITER,     64
    # Escape radius squared = 4.0
    # We'll compare |z|^2_scaled = (zr*zr + zi*zi) >> FRAC_BITS
    # against ESCAPE_THRESH = 4 * SCALE = 4096
    .eqv ESCAPE_THRESH, 4096    # 4096


########################
# main
########################
main:
    li      s0, 0              # s0 = y (row) = 0

row_loop:
	li		s6,HEIGHT
    bge     s0, s6, done   # if y >= HEIGHT: finished

    li      s1, 0              # s1 = x (col) = 0

col_loop:
	li		s6,WIDTH
    bge     s1, s6, end_row # if x >= WIDTH: go to next row

    ###################################
    # Compute c = (c_re, c_im) for pixel (x, y)
    # c_re = BASE_REAL + x * STEP_REAL
    # c_im = BASE_IMAG + y * STEP_IMAG
    # All in Q22.10
    ###################################

    # c_re in t0
    mv      t0, s1             # t0 = x
    li      t1, STEP_REAL
    mul     t0, t0, t1         # t0 = x * STEP_REAL
    li      t1, BASE_REAL
    add     t0, t0, t1         # t0 = c_re

    # c_im in t2
    mv      t2, s0             # t2 = y
    li      t3, STEP_IMAG
    mul     t2, t2, t3         # t2 = y * STEP_IMAG
    li      t3, BASE_IMAG
    add     t2, t2, t3         # t2 = c_im

    ###################################
    # Iterate z_{n+1} = z_n^2 + c
    # z = (zr, zi), initially 0
    ###################################
    li      t4, 0              # t4 = zr (Q22.10)
    li      t5, 0              # t5 = zi (Q22.10)
    li      t6, 0              # t6 = iter

iter_loop:
    ###################################
    # Check |z|^2 > 4:
    # |z|^2_scaled = (zr*zr + zi*zi) >> FRAC_BITS
    ###################################
    mul     a0, t4, t4         # a0 = zr*zr
    mul     a1, t5, t5         # a1 = zi*zi
    add     a0, a0, a1         # a0 = zr^2 + zi^2
    srai    a0, a0, FRAC_BITS  # a0 ? |z|^2 * SCALE

    li      a1, ESCAPE_THRESH  # 4 * SCALE
    bgt     a0, a1, escaped    # if |z|^2_scaled > 4*SCALE => escaped

    ###################################
    # If we've hit max iterations, treat as inside
    ###################################
    li      a2, MAX_ITER
    bge     t6, a2, inside     # if iter >= MAX_ITER => inside

    ###################################
    # Compute z^2 + c in Q22.10:
    #
    # zr_new = (zr*zr - zi*zi) >> FRAC_BITS + c_re
    # zi_new = (2*zr*zi)       >> FRAC_BITS + c_im
    ###################################

    # zr*zr - zi*zi
    mul     a0, t4, t4         # a0 = zr*zr
    mul     a1, t5, t5         # a1 = zi*zi
    sub     a0, a0, a1         # a0 = zr^2 - zi^2
    srai    a0, a0, FRAC_BITS  # a0 = (zr^2 - zi^2) in Q22.10

    # 2*zr*zi
    mul     a1, t4, t5         # a1 = zr*zi
    slli    a1, a1, 1          # a1 = 2*zr*zi
    srai    a1, a1, FRAC_BITS  # a1 = (2*zr*zi) in Q22.10

    # z = z^2 + c
    add     t4, a0, t0         # zr = zr_new + c_re
    add     t5, a1, t2         # zi = zi_new + c_im

    addi    t6, t6, 1          # iter++
    j       iter_loop

###################################
# Escaped before MAX_ITER (outside set)
###################################
escaped:
    j       color_pixel

###################################
# Reached MAX_ITER (inside set)
###################################
inside:
    j       color_pixel

###################################
# Compute pixel color based on t6 (iteration count)
###################################
color_pixel:
    # If t6 >= MAX_ITER => inside: black
    li      a0, MAX_ITER
    blt     t6, a0, outside_color

    # Inside Mandelbrot: black
    li      s7, 0x000000
    j       draw_pixel

outside_color:
    # Outside Mandelbrot:
    # Simple grayscale: val = min(255, t6 * 4)
    mv      a0, t6             # a0 = iter
    slli    a0, a0, 2          # a0 = iter * 4

    li      a1, 255
    ble     a0, a1, skip         # if a0 <= 255 skip clamp
    mv      a0, a1             # clamp to 255
skip:
    # RGB = val,val,val  => color = (val<<16)|(val<<8)|val
    mv      a1, a0             # val

    slli    s7, a0, 16         # s7 = val << 16 (R)
    slli    t3, a1, 8          # t3 = val << 8  (G)
    or      s7, s7, t3         # s7 = R|G
    or      s7, s7, a0         # s7 = R|G|B = 0x00RRGGBB

###################################
# Draw pixel using scrPut(row, col, color)
###################################
draw_pixel:
    # s0 = row (y), s1 = col (x), s7 = color
    scrPut  (s0, s1, s7)

    addi    s1, s1, 1          # x++
    j       col_loop

###################################
# End of row: go to next row
###################################
end_row:
    addi    s0, s0, 1          # y++
    j       row_loop

###################################
# Exit program
###################################
done:
    li      a7, 10             # ecall: exit (RARS-style)
    ecall

