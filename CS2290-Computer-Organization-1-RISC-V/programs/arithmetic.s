.data

.eqv op1, 23
.eqv op2, 34
.eqv op3, -34

.text
     li t1,op1
     li t2,op2
     add t3,t1,t2
     addi t4,t2,op3
     
     li t1,op2
     li t2,op3
     sub t4,t2,t1
     
     lui t4,1
     li t5, 4096
     mul t1,t4,t5
     
     mul t2,t1,t1
     mulh t3,t1,t1
     
     li t1,op1
     li t2,op2
     div t4,t2,t1
     divu t5,t2,t1
     
     li t1,op1
     li t2,op3
     div t4,t2,t1
     divu t5,t2,t1