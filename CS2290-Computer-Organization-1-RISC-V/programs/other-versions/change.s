.data 

prompt: 	.string "Enter your purchase ( <=100): "    
buffer:		.word 0  #to hold the purchase input
msgChange: 	.string  "Your change is "
msgCents: 	.string " cents.\n"
msgQuarters: 	.string " quarter(s) \n"
msgDimes: 	.string " dime(s) \n"
msgNickels: 	.string " nickel(s) \n"
msgPennies: 	.string " and penny(ies) \n"

# ---------------------------------------------------------------------------------

#.eqv quarters 25
#.eqv dimes 10
#.eqv nickels 5
#.eqv pennies 1
 
# --------------------------------------------------------------------------------- 
 
 
# ----------------------------
# Macros
# ----------------------------
.macro   	print_string(%str)
          	la a0, %str
       		li a7, 4
      		ecall
.end_macro      

.macro 		read_int(%buffer)
       		li a7, 5
       		ecall
       		la t0, %buffer 
      		sw a0, 0(t0)
       
      
.end_macro       

.macro 		print_int(%reg)
       		mv a0, %reg
      		li a7, 1
       		ecall
.end_macro       

# -----------------------------
# Main Program
# -----------------------------

 .text
 .global main
 
 
 main:
 
 read_purchase:
  	      print_string(prompt) #print prompt
  	      read_int(buffer)     #read purchase
 
 # calculate change
 process_change:
    	      lw t0, buffer # t0 = purchase
    	      li t1, 100    # t1 =100 cents
    	      sub t2, t1, t0  # t2 = change
 
 #display change amount
              print_string(msgChange)
              print_int(t2) #change
              print_string(msgCents)
    
 quarters:
              li t3, 25
              divu t4, t2, t3 #t4 = t2 / t3 quarters
              remu t2, t2,t3 #t2 = t2 % t3 remainder
       	      print_int(t4) #printquarters
              print_string(msgQuarters)
       
 dimes: 
              li t3, 10
              divu t4, t2, t3 # t4 = t2 / t3 dimes
              remu t2, t2, t3 #t2 = t2 % t3  remainder     
              print_int(t4) #printdimes
              print_string(msgDimes)
       
 nickels_calc:
              li t3, 5
              divu t4, t2,t3 #t4 = t2 / t3 nickels
              remu t2, t2,t3 #t2 = t2 % t3 remainder
              print_int (t4) #printnickels
              print_string(msgNickels)
       
 pennies: 
              print_int(t2)     #remainder becomes pennies
              print_string(msgPennies)       
             
                      
 exit:
              li a7, 10
              ecall
