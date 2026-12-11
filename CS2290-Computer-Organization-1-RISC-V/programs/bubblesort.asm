.eqv	N 9
.data
#arr:	.word 9,8,7,6,5,4,3,2,1
arr:	.word 1,2,3,4,5,6,7,8,9
.text
	li	s6,0		#swap = false
	li	t0,N		# t0 = i
	addi	t0,t0,-1
outer_for:
	beqz	t0,done_outer
	li	t1,0		#t1 = j
inner_for:
	bge	t1,t0,done_inner
#
#  body of inner for loop
#	
	la	s0,arr
	mv	s1,t1
	slli	s1,s1,2
	add	s0,s0,s1   # s0 = address of arr[j]
	lw	s1,(s0)	   
	lw	s2,4(s0)   # s1 = arr[j], s2 = arr[j+1]
	ble	s1,s2,done_inner
# swap
	li	s6,1        #swap = true
	xor   	s1,s1,s2
	xor   	s2,s1,s2
	xor   	s1,s1,s2
	sw	s1,(s0)
	sw	s2, 4(s0)
	addi	t1,t1,1
	j	inner_for
done_inner:
	beqz	s6,done_outer
	addi	t0,t0,-1
	j	outer_for
done_outer:

		
