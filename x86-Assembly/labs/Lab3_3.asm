INCLUDE Irvine32.inc

.data
input_msg1 BYTE "Enter Value for X  : ", 0
input_msg2 BYTE "Enter Value for Y : ", 0
input_msg3 BYTE "Enter Value for Z : ", 0

output_msg1 BYTE "X = : ", 0
output_msg2 BYTE "Y = : ", 0
output_msg3 BYTE "Z = : ", 0

output_msg4 BYTE "Value of sum = ",0
output_msg5 BYTE "Hex Value = " ,0

output_msg6 BYTE "Value of dif = ",0
output_msg7 BYTE "Hex Value = " ,0

xval WORD 0
yval WORD 0
zval WORD 0
sumval WORD 0
difval WORD 0

.code
main PROC
    call Clrscr



    mov edx, OFFSET input_msg1
    call WriteString
    call ReadDec
    mov xval, ax
mov cx,xval
    call Crlf

    mov edx, OFFSET input_msg2
    call WriteString
    call ReadDec
    mov yval, ax
mov bx,yval
    call Crlf

    mov edx, OFFSET input_msg3
    call WriteString
    call ReadDec
    mov zval, ax  
    call Crlf

    mov edx, OFFSET output_msg1
    call WriteString
    mov ax, xval
    call WriteInt
    call Crlf

    mov edx, OFFSET output_msg2
    call WriteString
    mov ax, yval
    call WriteInt
    call Crlf

    mov edx, OFFSET output_msg3
    call WriteString
    mov ax, zval
    call WriteInt
    call Crlf
    call Crlf

    mov edx, OFFSET output_msg4
    call WriteString
    mov ax, xval
    add ax, yval
    add ax, zval
    mov sumval, ax
    call WriteInt
    call Crlf
    call Crlf

    mov edx, OFFSET output_msg5
    call WriteString
    mov ax, sumval
    call WriteHex
    call Crlf
    call Crlf

mov edx, OFFSET output_msg6
    call WriteString
    mov ax, xval
    sub ax, yval
    sub ax, zval
    mov difval, ax
    call WriteInt
    call Crlf
    call Crlf

    mov edx, OFFSET output_msg7
    call WriteString
    mov ax, difval
    call WriteHex
    call Crlf
    call Crlf

    exit
main ENDP
END main