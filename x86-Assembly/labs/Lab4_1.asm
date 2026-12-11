INCLUDE Irvine32.inc

.data
smiley BYTE 40h  

.code
main PROC
    call Clrscr          ; Clear the screen
    
    mov ecx, 80  
	; Loop 80 times (columns 0 to 79)
    mov dh, 0          ; Set row (you can change it as needed)

    mov dl, 0            ; Start at column 0
version1:
    call Gotoxy          ; Move cursor to (row = 10, col = dl)
    mov edx, OFFSET smiley
    call WriteString     ; Write smiley face "?"

    inc dl               ; Move to the next column
    loop version1        ; Repeat until the entire row is filled

    exit
main ENDP
END main
