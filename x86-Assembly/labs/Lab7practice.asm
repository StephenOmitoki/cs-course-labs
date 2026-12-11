INCLUDE Irvine32.inc

.data
smiley BYTE 40h       ; Smiley face character
space BYTE " ", 0     ; To erase the previous smiley
keyInput BYTE ?       ; Variable to store key input
direction BYTE 1      ; Variable to control direction: 1 for right, -1 for left
paused BYTE 0         ; Variable to control the pause state: 0 for running, 1 for paused

.code
main PROC
    call Clrscr       ; Clear the screen once

    mov cx, 80        ; Loop 80 times (columns 0 to 79)
    mov dh, 0         ; Set row (you can change it as needed)
    mov dl, 0         ; Start at column 0

loop_start:
    cmp paused, 1
    je pause_loop
    cmp dl, 0
    je skip_erase     ; Skip erasing on the first iteration

    sub dl, direction ; Move to the previous position
    call Gotoxy       ; Move cursor to erase the previous smiley
    mov al, space     ; Load space character to clear previous position
    call WriteChar    ; Write space to erase the previous smiley

    add dl, direction ; Move to the next position
skip_erase:
    call Gotoxy       ; Move cursor to new position
    mov al, smiley    ; Load smiley face character
    call WriteChar    ; Write smiley face

    mov eax, 100      ; Small delay for smooth animation (100 ms)
    call Delay

    ; Check for key press to change direction or pause/resume
    call ReadKey
    mov keyInput, al  ; Store the key input
    
    cmp keyInput, 'L'
    je check_right_direction
    cmp keyInput, 'A'
    je check_left_direction
    cmp keyInput, ' '
    je toggle_pause

check_right_direction:
    cmp direction, 1
    jne continue
    neg direction
    jmp continue

check_left_direction:
    cmp direction, -1
    jne continue
    neg direction

toggle_pause:
    xor paused, 1    ; Toggle the pause state
    jmp continue

pause_loop:
    call ReadKey
    mov keyInput, al
    cmp keyInput, ' '
    je toggle_pause
    jmp pause_loop

continue:
    add dl, direction ; Increment/decrement column for the next loop iteration
    dec cx            ; Decrement loop counter
    jnz loop_start    ; Jump back to the loop start if cx != 0

    call Waitmsg      ; Wait for user input before exiting

exit
main ENDP
END main
