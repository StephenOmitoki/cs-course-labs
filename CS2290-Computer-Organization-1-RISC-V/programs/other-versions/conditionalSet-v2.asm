#    if ((t1 > t0) && (t3 < t2) && (t5 == t4)) {
#    / / do something
#    } else  {
#      // do something else
#   }
#
#  use condtional set first
#
.text
	li	t0,100
	li	t1,112
	li	t2, 45
	li	t3, 12
	li	t4, 46
	li	t5,46
	slt 	a0,t3,t2  # a0 = 1 if t3< t2, else 0
	slt 	a1,t0,t1  # a1 = 1 if t0 < t1 , else 0
	sub	a2,t5,t4
	seqz	a2,a2	  # a2 = 1 if t5 == t4, else 0
	and	a0,a0,a1
	and	a0,a0,a2
	
	