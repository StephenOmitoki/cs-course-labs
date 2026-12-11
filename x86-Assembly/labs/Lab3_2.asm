INCLUDE Irvine32.inc

.data
    hello1_msg BYTE "Math Drill - Enter two values and get the following results: ", 0
    hello2_msg BYTE "+ Addition", 0
    hello3_msg BYTE "- Subtraction", 0
    hello4_msg BYTE "Enter value for EAX: ", 0
    hello5_msg BYTE "Enter value for EBX: ", 0
    hello6_msg BYTE "Enter value for ECX: ", 0
    
    output_msg1 BYTE "Sum in EAX: ", 0
    output_msg6 BYTE "Press [Enter] to continue...", 0

    xval DWORD 0
    yval DWORD 0
    zval DWORD 0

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
    mov ebx, yval

    mov edx, OFFSET hello6_msg
    call WriteString
    call ReadDec
    mov zval, eax
    mov ecx, zval

    call Crlf
    call Crlf

    mov eax, xval
    add eax, yval
    add eax, zval

    mov edx, OFFSET output_msg1
    call WriteString
    call WriteDec
    call Crlf

    mov edx, OFFSET output_msg6
    call WriteString
    call Crlf

    exit

MAIN ENDP
END MAIN
