.data
timerI:	.string "timer!\n"
.eqv	timecmp,0xFFFF0020

.globl _start
.align 2
.text
# Three things must be done before an interrupt can be set:
# The address of your interrupt handler must be stored in the utvec CSR
# The fourth bit of the uie CSR must be set to 1 (ie. ori uie, uie, 0x10)
# The zeroth bit of the ustatus CSR must be set to 1 (ie. ori ustatus, ustatus, 0x1)
#To set the timer you must write the time that you want the timer to go off (called timecmp)
# as a 64 bit integer at the address of 0xFFFF0020 for the lower 32 bits and 0xFFFF0024 
# for the upper 32 bits. An interrupt will occur when the time is greater than or equal 
# to timecmp which is a 64 bit integer (interpreted as milliseconds) stored at 0xFFFF0020 
# for the lower 32 bits and 0xFFFF0024 for the upper 32 bits. To set the timer you must 
# set timecmp (using a sw instruction) to be the time that you want the timer to go off at.
 
_start:

    la t0, interrupt_handler
    csrrw zero, utvec, t0
    
 	li t0, 0x1
    csrrw zero, ustatus, t0
    
    li t0, 0x80
    csrrw zero, uie, t0

    # ... main program code ...

    # Example: Trigger a timer interrupt (in a real scenario, this would be hardware)
    # For simulation, you might need to manually trigger or set up a timer
 
 	li	a0,1000
 	li	a1,0
    li  t0, -1
    li t1, timecmp
    sw t0, 0(t1)
    sw a1, 4(t1)
    sw a0, 0(t1)
     	
indef:
    j indef  # Loop indefinitely or exit

interrupt_handler:
 	la	a0,timerI
 	li	a7,4
 	ecall
 	
  	li	a0,1000
 	li	a1,0
    li  t0, -1
    li t1, timecmp
    sw t0, 0(t1)
    sw a1, 4(t1)
    sw a0, 0(t1) 	
  
    uret # Return from interrupt

