###########################################################
# Program: Array Count + Modify
# Description: Reads N (1 <= N <= 20), accepts N integers,
#              reads a target number,
#              counts how many times it appears,
#              replaces each array value with (target - value),
#              then displays the results.
# Author: Stephen Omitoki
###########################################################


        
# ----------------------------------------------------------------
# CONSTANTS 
# ----------------------------------------------------------------

.eqv MAX, 20 # maximum number of values
.eqv MIN, 1  # minimum number of values
               
                                
.data
promptN:   .string "How many values? "
msgErr:    .string " N must be <=20 and >0\n"
promptVal: .string " value "
colon:     .string ": "
promptNum: .string "Enter an Integer? "

msgCountA: .string "The number "
msgCountB: .string " appeared "
msgCountC: .string " times in the array\n"
msgMod:    .string "modified array -> "

newline:   .string "\n"
space:     .string " "




# ----------------------------------------------------------------
# MACROS
# ----------------------------------------------------------------
        .macro print_str(%label)
            la   a0, %label       # a0 = address of string
            li   a7, 4            # syscall: print string
            ecall
        .end_macro

        .macro print_int(%reg)
            mv   a0, %reg         # a0 = integer to print
            li   a7, 1            # syscall: print integer
            ecall
        .end_macro

        .macro read_int(%reg)
            li   a7, 5            # syscall: read integer
            ecall
            mv   %reg, a0         # store into target register
        .end_macro

        .macro newline
            print_str(newline)
        .end_macro


# ----------------------------------------------------------------
# MAIN PROGRAM
# ----------------------------------------------------------------
.text
.globl main

# --------------------------------------------------------------------
# STACK FRAME LAYOUT
#
# sp +0 ... sp +27 : scratch space
# sp +28 ... sp +107 : space for 20 ints (80 bytes)
#
# saved registers:
# sp +108 = s3 (base of array)
# sp +112 = s2 (count)
# sp +116 = s1 (Num)
# sp +120 = s0 (N)
# sp +124 = ra( return)
# --------------------------------------------------------------------- 

main:
        addi  sp, sp, -128       # allocate 128 bytes
        
        sw    ra, 124(sp)          # save return address
        sw    s0, 120(sp)           # save N
        sw    s1, 116(sp)           # save Num
        sw    s2, 112(sp)           # save scount
        sw    s3, 108(sp)           # array base pointer
        
        addi s3, sp, 28            #s3 =  basee of array (20 integers)


# ------------------ READ VALID N ------------------
ask_N:
        print_str(promptN)        # print "How many values?"
        read_int(t0)              # t0 = user input

        li    t1, MIN              # t1 = lower bound
        blt   t0, t1, invalid_N   # if N < 1 , invalid
        li    t1, MAX             # t1 = MAX (=20)
        bgt   t0, t1, invalid_N   # if N > 20 , invalid

        mv    s0, t0              # save valid N in s0
        j     read_array          # continue


invalid_N:
        print_str(msgErr)         # print error message
        j     ask_N               # re-ask N


# ------------------ READ ARRAY VALUES ------------------
read_array:
        li    t1, 0               # t1 = index i = 0

input_loop:
        beq   t1, s0, input_done  # if i == N , stop

        print_str(promptVal)      # " value "
        print_int(t1)             # display index
        print_str(colon)          # ": "

        read_int(t2)              # t2 = user input value

  #      la    t3, arr             # t3 = base of arr
        slli  t4, t1, 2           # t4 = i * 4 (byte offset)
        add   t3, s3, t4          # t3 = &arr[i]
        sw    t2, 0(t3)           # arr[i] = value

        addi  t1, t1, 1           # i++
        j     input_loop

input_done:
        newline
        print_str(promptNum)      # prompt target number
        read_int(s1)              # s1 = number to search
        
        sw ra, 124(sp)            #save ra
# -------------------- PROCESS ARRAY ---------------------
	jal process_array
	         
# ------------------- DISPLAY RESULTS -------------------- 
show_results:
        newline
        print_str(msgCountA)      # "The number "
        print_int(s1)             # display target number
        print_str(msgCountB)      # " appeared "
        print_int(s2)             # display count
        print_str(msgCountC)      # " times in the array"

        newline
        print_str(msgMod)         # show modified array header
        
        sw ra, 124(sp)            #save ra
	
	jal print_array

        lw ra, 124(sp)            #restore ra
# ------------------ EXIT + RESTORE ------------------
program_end:
        newline

        lw    s3, 108(sp)           # restore s3
        lw    s2, 112(sp)           # restore s2
        lw    s1, 116(sp)           # restore s1
        lw    s0, 120(sp)           # restore s0
        lw    ra, 124(sp)           # restore return addr
        
        addi  sp, sp, 128           # pop stack frame

        li    a7, 10              # syscall: exit
        ecall



# ---------------------- PROCESS ARRAY ROUTINE -------------------
# Arguments: s0 = N, s1 = target number
# returns: s2 = count

 
process_array:
	 
# ------------------ COUNT + MODIFY ----------------------
        li    s2, 0               # s2 = count = 0
        li    t1, 0               # t1 = i = 0

process_loop:
        beq   t1, s0, done   # finished scanning

       # la    t3, arr             # t3 = base of arr
        slli  t4, t1, 2           # t4 = i * 4
        add   t3, s3, t4          # t3 = &arr[i]
        lw    t5, 0(t3)           # t5 = arr[i]

        bne   t5, s1, no_match    # if arr[i] != Num , skip
        addi  s2, s2, 1           # count++

no_match:
        sub   t6, s1, t5          # t6 = Num - arr[i]
        sw    t6, 0(t3)           # arr[i] = modified value

        addi  t1, t1, 1           # i++
        j     process_loop

done:
	ret
	
# ------------------ PRINT ARRAY ROUTINE ------------------
#Arguments: s0 = N
print_array:
      

        li    t1, 0               # reset i = 0

print_loop:
        beq   t1, s0, print_done  # stop when printed N

       # la    t3, arr             # t3 = base arr
        slli  t4, t1, 2           # t4 = i * 4
        add   t3, s3, t4          # t3 = &arr[i]
        lw    t5, 0(t3)           # t5 = arr[i]

        print_int(t5)             # print value
        print_str(space)          # print space

        addi  t1, t1, 1           # i++
        j     print_loop
        
print_done:
	newline
	ret


