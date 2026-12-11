INCLUDE Irvine32.inc

.data
smiley BYTE 40h        ; Smiley face character
space BYTE " ", 0       ; To erase the previous smiley

.code
main PROC
    call Clrscr          ; Clear the screen once
    
    mov cx, 80           ; Loop 80 times (columns 0 to 79)
    mov dh, 0            ; Set row (you can change it as needed)
    mov dl, 0            ; Start at column 0

version3:
    cmp dl, 0
    je skip_erase        ; Skip erasing on the first iteration
    
    dec dl               ; Move to the previous position
    call Gotoxy          ; Move cursor to erase the previous smiley
    mov al, space        ; Load space character to clear previous position
    call WriteChar       ; Write space to erase the previous smiley

    inc dl               ; Move to the next position
skip_erase:
    call Gotoxy          ; Move cursor to new position
    mov al, smiley       ; Load smiley face character
    call WriteChar       ; Write smiley face

    mov eax, 100         ; Small delay for smooth animation (100 ms)
    call Delay

    inc dl               ; Increment column for the next loop iteration
    loop version3        ; Repeat for each column

    call Waitmsg         ; Wait for user input before exiting

    exit
main ENDP
END main
