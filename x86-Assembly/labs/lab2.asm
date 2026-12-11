INCLUDE  Irvine32.inc

.data
    hello1_msg BYTE "Enter value for X : ", 0
    hello2_msg BYTE "Enter value for Y : ", 0

    output_msg1 BYTE "X = ", 0
    output_msg2 BYTE "Y = ", 0

    output_msg3 BYTE "Hex X = ", 0
    output_msg4 BYTE "Hex Y = ", 0

    output_msg5 BYTE "Binary X = ", 0
    output_msg6 BYTE "Binary Y = ", 0
	
	output_msg7 BYTE "Please [Enter] to continue... ",0

    xval DWORD 12
    yval DWORD 31

.code
main PROC

    
    call Clrscr

    
    mov edx, OFFSET hello1_msg
    call WriteString
    call ReadDec
    mov xval, eax          
    call Crlf
	

    
    mov edx, OFFSET hello2_msg
    call WriteString
    call ReadDec
    mov yval, eax          
    call Crlf
	call Crlf

    
    mov edx, OFFSET output_msg1
    call WriteString
    mov eax, xval
    call WriteDec
    call Crlf
	

    
    mov edx, OFFSET output_msg2
    call WriteString
    mov eax, yval
    call WriteDec
    call Crlf
	call Crlf

    
    mov edx, OFFSET output_msg3
    call WriteString
    mov eax, xval
    call WriteHex
    call Crlf
	

    
    mov edx, OFFSET output_msg4
    call WriteString
    mov eax, yval
    call WriteHex
    call Crlf
	call Crlf

    
    mov edx, OFFSET output_msg5
    call WriteString
    mov eax, xval
    call WriteBin
    call Crlf
	

    
    mov edx, OFFSET output_msg6
    call WriteString
    mov eax, yval
    call WriteBin
    call Crlf
	
	call Crlf
	  
	  
    
   
	  
	  mov edx, OFFSET output_msg7
	  call WriteString
	  call ReadDec
	

main ENDP
END main
