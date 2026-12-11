.data
prompt: .string "Enter a lower case letter: "
msg1:   .string "Upper case version of "
msg2:   .string " is "
buffer: .space 2        # to hold the single letter and null terminator
upper:  .space 2        # to hold uppercase version

.eqv print 4
.eqv read 8
.eqv exit 10

.macro printStr(%str)
    la a0, %str
    li a7, print
    ecall
.end_macro

.macro readStr(%buffer, %len)
    la a0, %buffer
    li a1, %len
    li a7, read
    ecall
.end_macro

.text
.global main

main:

    # Prompt user
    printStr(prompt)
    readStr(buffer, 2)       # read one character 

    # Load character from buffer
    la t0, buffer
    lbu t1, 0(t0)            # t1 = lowercase letter

    # Convert to uppercase (subtract 32)
    addi t1, t1, -32

    # Store result in upper buffer
    la t2, upper
    sb t1, 0(t2)
    sb zero, 1(t2)           # null terminator

    # Display message
    printStr(msg1)
    printStr(buffer)
    printStr(msg2)
    printStr(upper)

    # Exit
    li a7, exit
    ecall
