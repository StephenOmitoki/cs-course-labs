INCLUDE Irvine32.inc

.data
    prompt_msg BYTE "Enter a value for EAX: ", 0
    output_msgEAX BYTE "EAX = ", 0
    output_msgAX BYTE "AX = ", 0
    output_msgAL BYTE "AL = ", 0
	bValue DWORD 4
	aValue WORD 2
	cValue BYTE 1
	
    
	output_msg BYTE "Please [Enter] to continue... ",0
	
.code
main PROC

call Clrscr

    
    mov edx, OFFSET prompt_msg
    call WriteString
    call ReadDec
    mov bValue, eax          
    call Crlf
	
	mov edx, OFFSET output_msgEAX
      mov  ebx,TYPE bValue
	  call WriteString
      call WriteHexB
	  call Crlf
	   
	  
	   mov edx, OFFSET output_msgAX
	  mov  ebx,TYPE aValue
	  call WriteString
      call WriteHexB
	  call Crlf
	  


	
      mov edx, OFFSET output_msgAL
      mov  ebx,TYPE cValue
	  call WriteString
      call WriteHexB
	  call Crlf
	   call Crlf
	  
	  
    
   
	  
	  mov edx, OFFSET output_msg
	  call WriteString
	  call ReadDec


    
exit
main ENDP
END main
