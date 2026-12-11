INCLUDE Irvine32.inc

.data
    smiley BYTE 40h         ; Smiley face character
    smileyPos BYTE 0          ; Starting position of the smiley
    direction BYTE 1        ; 1 for right, -1 for left
    isPaused BYTE 0         ; 0 for running, 1 for paused

.code
main PROC
    mov ecx, 80            ; Set maximum screen width

GameLoop:
    call ReadKey           ; Read key press
    jz   NoKey             ; If no key pressed, continue

    ; Process key input
    cmp ah, 1Eh           ; Compare with 'A' key
    jne CheckL             ; If not 'A', check 'L'
    cmp direction, 1       ; If moving right
    jne NoKey              ; If not moving right, ignore
    mov direction, -1      ; Change direction to left
    jmp NoKey

CheckL:
    cmp ah, 26h           ; Compare with 'L' key
    jne CheckSpace         ; If not 'L', check for space
    cmp direction, -1      ; If moving left
    jne NoKey              ; If not moving left, ignore
    mov direction, 1       ; Change direction to right
    jmp NoKey

CheckSpace:
    cmp dx, 20h           ; Compare with spacebar
    jne NoKey              ; If not space, continue
    xor isPaused, 1        ; used for flipping the switch that pauses/starts the game

NoKey:
    cmp isPaused, 1        ; If paused, skip movement
    je DrawSmiley

    call ClrScr            ; Clear the screen

    movzx eax, direction
    movzx ebx, smileyPos
    add bl, al
    mov smileyPos, bl        ; Update smiley position

    cmp smileyPos, 0         ; Check for left boundary
    je EndGame
    cmp smileyPos, 79        ; Check for right boundary
    je EndGame

DrawSmiley:
    mov dh, 0             ; Start at the first line
    mov dl, smileyPos        ; Set current smiley position
    call Gotoxy            ; Move cursor to the smiley position
    mov al, smiley         ; Load smiley face character
    call WriteChar         ; Display the smiley (just the character)

    mov eax, 100           ; Delay for smooth animation (100 ms)
    call Delay             ; Add delay for visual effect

    jmp GameLoop           ; Repeat the game loop

EndGame:
    call ClrScr            ; Clear screen before game over message
    mov dh, 12             ; Row 12 for game over
    mov dl, 30             ; Column 30 for message
    call Gotoxy
    mov al, ' '            ; Blank space (removes any excess character)
    call WriteChar
    movzx eax, smileyPos
    call WriteDec

    mov eax, 5000          ; Wait for 5000 ms before exit
    call Delay
    exit

main ENDP
END main
