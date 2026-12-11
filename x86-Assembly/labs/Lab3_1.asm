INCLUDE Irvine32.inc

.data
    hello1_msg BYTE "Math Drill - Enter two values and get the following results: ", 0
    hello2_msg BYTE "+ Addition", 0
    hello3_msg BYTE "- Subtraction", 0
    hello4_msg BYTE "Enter value for X: ", 0
    hello5_msg BYTE "Enter value for Y: ", 0
    output_msg1 BYTE "X  = ", 0
    output_msg2 BYTE "Y  = ", 0
    output_msg3 BYTE "X + Y = ", 0
    output_msg4 BYTE "X - Y = ", 0
    output_msg5 BYTE "Hex value = ", 0
    output_msg6 BYTE "Press [Enter] to continue...", 0

    xval DWORD 4
    yval DWORD 4

.code
MAIN PROC
    call Clrscr

    mov edx, OFFSET hello1_msg
    call WriteString
    call Crlf
    call Crlf
    
    mov edx, OFFSET hello2_msg
    call WriteString
    call Crlf
    mov edx, OFFSET hello3_msg
    call WriteString
	call Crlf
	call Crlf
    


    mov edx, OFFSET hello4_msg
    call WriteString
    call ReadDec
    mov xval, eax
    

    mov edx, OFFSET hello5_msg
    call WriteString
    call ReadDec
    mov yval, eax
    

   
    mov edx, OFFSET output_msg1
    call WriteString
    mov eax, xval
    call WriteDec

    mov dh, 5
    mov dl, 30
    call Gotoxy
    mov edx, OFFSET output_msg5
    call WriteString
    mov eax, xval
    call WriteHex
    call Crlf

    mov edx, OFFSET output_msg2
    call WriteString
    mov eax, yval
    call WriteDec

    mov dh, 6
    mov dl, 30
    call Gotoxy
    mov edx, OFFSET output_msg5
    call WriteString
    mov eax, yval
    call WriteHex
    call Crlf

   
    mov edx, OFFSET output_msg3
    call WriteString
    mov eax, xval
    add eax, yval
    call WriteDec

    mov dh, 7
    mov dl, 30
    call Gotoxy
    mov edx, OFFSET output_msg5
    call WriteString
    mov eax, xval
    add eax, yval
    call WriteHex
    call Crlf

    
    mov edx, OFFSET output_msg4
    call WriteString
    mov eax, xval
    sub eax, yval
    call WriteDec

    mov dh, 8
    mov dl, 30
    call Gotoxy
    mov edx, OFFSET output_msg5
    call WriteString
    mov eax, xval
    sub eax, yval
    call WriteHex
    call Crlf

	call Crlf
    mov edx, OFFSET output_msg6
    call WriteString
    call Crlf

    exit

MAIN ENDP
END MAIN
