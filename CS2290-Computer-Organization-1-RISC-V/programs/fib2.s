.data

.macro print_string(%label)
	la a0, %label
	li a7, 4
	ecall
.end_macro

.macro print_int(%reg)
	mv a0, %reg
	li a7, 1
	ecall
.end_macro

.macro	read_int(%reg)
	li a7, 5
	ecall
	mv %reg, a0
.end_macro							

.macro 	push(%reg)
	addi sp, sp, -4
	sw %reg, 0(sp)
.end_macro

.macro	pop (%reg)
	lw %reg, 0(sp)
	addi sp, sp, 4
.end_macro

.text
.global main
	j main
fib: 
	push (ra)
	li t1,0
	beq a0, t1, base0
	
	li t1, 1
	beq a0, t1, base1
	
	addi a0, a0, -1
	push(a0)
	
	jal fib
	#push(a0)
	pop(a1)
	pop(a0)
	
	pop(a1)
	pop(a0)
	
        addi a0, a0, -1
        jal fib
        
        add a0, a0, a1
        j endfib
        		
base0:
 	li a0, 0
 	j endfib

base1: 
	li a0, 1
	 	 	
endfib:
        pop(ra)
        ret 			
main: 
	 li a0, 6
	 jal fib
	 
	 print_int(a0)
	 
	 li a7, 10
	 ecall
	 						