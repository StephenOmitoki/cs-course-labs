#  this is the assembly version of the following C++ program
#  
#   const int MAX = 10;
#   int numbers[MAX] ={7,6,5,23,45,4,1,2,3,4};
#
#   int findMax(int *arr, int n) {
#        int largest = *arr;
#		 arr++;
#        for (int i=1; i < n; i++,arr++) {
#             if ( *arr > largest ) 
#                   largest = *arr;
#        }
#        return largest;
#    }
#
#   int main() {
#         std::cout << "largest is " << findMax(numbers,MAX) << '\n';
#         return 0;
#    }

.eqv	MAX 10
#--------------------- D A T A --------------------------
.data
numbers:	.word 	7,6,5,23,45,4,1,2,3,99  # we assume ints are 32 bits                        
mess:		.string "largest is "
#--------------------- T E X T --------------------------
.text
main:
	la		a0,numbers  # a0 is our first parameter
	li		a1,MAX      # a1 is our second parameter
	jal 	findMax		# when findMax returns we will have max in a0
	mv		t0,a0		# we need to save it
#   this is our cout
	la		a0,mess
	li		a7,4
	ecall
	mv		a0,t0
	li		a7,1
	ecall
	li		a0,'\n'
	li		a7,11
	ecall
# this is our return	
	li		a7,10
	ecall
	
findMax:
#
#	a0= holds address of array , a1 = number of elements in array
#
	lw		t0,(a0)  # t0 - current max
	li		t1,1
	addi	a0,a0,4  # next word!!!
for:
	bge		t1,a1,endfor
	lw		t2,(a0)
	bgt		t0,t2,skip
	mv		t0,t2
skip:
	addi	t1,t1,1
	addi	a0,a0,4
	j		for
endfor:
	mv		a0,t0
	ret
	
	
	
	
	
	

                           
