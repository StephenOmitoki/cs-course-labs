#
# program to use the bitmap display tool
#
.eqv N,256
.eqv base,0x10010000

.macro scrPut(%i,%j,%val)
#
# macro converts row and column values to a linear offset and writes
# at that location
#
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
.end_macro

# generic looping mechanism
.macro for (%regIterator, %from, %to)
	li 	%regIterator, %from
	li	t4,%to
	Loop:
	mv	a0, %regIterator
	mv	a1, %regIterator
	li 	a2, 0x00ff0000
	scrPut(a0,a1,a2) 
	addi 	%regIterator, %regIterator, 1
	ble 	%regIterator, t4, Loop
.end_macro

.text
	for(t0,0,255)
