#
#	Franco Carlacci
#	class assignment #1
#
#	this program will fill an array with 
#       2 <=random value <= 12 display it
# 	and search the array for a value 
#	provided to it by the user. It will either find it 
#	and display its location, or it will print not found
#	array cannot contain more than N elements
#

.eqv	MAX 20

#------------------------- M A C R O S ------------------------
.macro RANDNUM(%lo,%hi)
#
#  produces random number [%lo,%hi)
#  %lo - lower bound
#  %hi - upper bound
#  uses register - a0,a1,a7
#  a0 contains random value
#
	li	a0,%lo
	li	a1,%hi
	sub	a1,a1,a0
	mv	a0,zero
	li	a7,42
	ecall
	addi	a0,a0,%lo
.end_macro

.macro DUMP_ARR(%arr,%lo,%hi)
#
# dumps elements of array %arr in range [%lo,%hi]
#
#	uses t0,t1,t2,a0,a2,a7
#
	li	t0,%lo
	li	t1,%hi
	la	a2,%arr  # base address of array
#
# we need to jump ahead 4*%lo locations
	mv	t2,t0
	slli	t2,t2,2
	add	a2,a2,t2	
for:
	bge	t0,t1,endfor
	lw 	a0,(a2)
	li	a7,1
	ecall
	li	a0,' '
	li	a7,11
	ecall
	
	addi	a2,a2,4 # 4 bytes = i word
	addi	t0,t0,1
	j	for
endfor:	
.end_macro

.macro FILL_ARR(%arr,%hi,%low,%up)
#
#  fills elements [0,%hi] of array %arr with random values
# between [%low,%up]
#
#  uses t0,t1,a2
#
	mv	t0,zero
	li	t1,%hi
	la	a2,%arr  # base address of array
#
# fill array with random values
#
for:
	bge	t0,t1,endfor
	RANDNUM(%low,%up)
	sw 	a0,(a2)
	addi	a2,a2,4 # 4 bytes = i word
	addi	t0,t0,1
	j	for
endfor:	
.end_macro
#------------------------D A T A-----------------------
.data
arr:		.word 	0xff:MAX
request:	.string "enter a number ? "
ok:		.string "\nfound at location "
notok:		.string "\nNumber not found!\n"
		
#------------------------T E X T-----------------------
.text
	FILL_ARR(arr,MAX,2,13)
	DUMP_ARR(arr,0,MAX)
	la	a0,request
	li	a7,51
	ecall
#
# a0 hold integer we are looking for
# move it to t2
# lets look for it in arr

	mv	t2,a0
	mv	t0,zero
	li	t1,MAX
	la	a2,arr  # base address of array
for:
	bge	t0,t1,endfor
	lw 	a1,(a2)
	bne	t2,a1,next
#	found
#	print location
	la	a0,ok
	li	a7,4
	ecall
	mv	a0,t0
	li	a7,1
	ecall
# end for loop
	j	endfor
next:	
	addi	a2,a2,4 # 4 bytes = 1 word
	addi	t0,t0,1
	j	for
endfor:	
#
# if loop counter equals max we didnt find it.
	bne	t0,t1,end_prog
	la	a0,notok
	li	a7,4
	ecall	
	
end_prog: