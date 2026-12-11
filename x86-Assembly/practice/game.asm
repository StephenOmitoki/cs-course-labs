INCLUDE Irvine32.inc
INCLUDE Macros.inc

.data
    smiley          BYTE 40h              ; Smiley face character
    ballPos         BYTE 40               ; Starting column position of the ball
    ballRow         BYTE 12               ; Starting row position of the ball (middle row)
    direction       BYTE 1                ; 1 for right, -1 for left
    isPaused        BYTE 0                ; 0 for running, 1 for paused
    leftBoundary    BYTE 0                ; Initial left boundary
    rightBoundary   BYTE 79               ; Initial right boundary
    score           DWORD 0  
    gameOverMsg     BYTE "Game Over, You have hit the boundary. ", 0
    scoreStr        BYTE "Score: ", 0      ; Corrected from 'scoreString'
    right           BYTE "Press A to move LEFT", 0
    left            BYTE "Press L to move RIGHT", 0
    pausse          BYTE "Press spacebar to PAUSE", 0

.code
main PROC
    mov ecx, 80             ; Maximum screen width (80 columns)
    call crlf

    ; Display strings
    mov edx, OFFSET right  
    call WriteString
    call crlf

    mov edx, OFFSET left  
    call WriteString
    call crlf

    mov edx, OFFSET pausse  
    call WriteString
    call crlf

GameLoop:
    call ReadKey            ; Read key press
    jz   NoKey              ; If no key, continue the loop

    cmp al, 61h             ; Check if 'A' is pressed (left)
    jne CheckL              ; If not 'A', check 'L'
    cmp direction, 1        ; If moving right, change to left
    jne NoKey
    mov direction, -1
    inc score
    jmp DrawBoundaries

CheckL:
    cmp al, 6Ch             ; Check if 'L' is pressed (right)
    jne CheckSpace          ; If not 'L', check for space
    cmp direction, -1       ; If moving left, change to right
    jne NoKey
    mov direction, 1
    inc score
    jmp DrawBoundaries

CheckSpace:
    cmp al, 20h             ; Check if spacebar is pressed
    jne NoKey               ; If not space, continue
    xor isPaused, 1         ; Toggle pause state

NoKey:
    cmp isPaused, 1         ; If paused, skip movement
    je DrawSmiley

    movzx eax, direction    ; Update position
    movzx ebx, ballPos
    add bl, al
    mov ballPos, bl         ; Update ball position

    mov al, leftBoundary    
    mov bl, rightBoundary   

    cmp ballPos, al          ; Left boundary
    je EndGame
    cmp ballPos, bl          ; Right boundary
    je EndGame

DrawSmiley:
    mov dh, 5               
    mov dl, ballPos         ; Column is ball position
    call Gotoxy             ; Move cursor to the position
    mov al, smiley          ; Display the ball (smiley)
    call WriteChar

    mov eax, 100            ; delay for animation
    call Delay

    mov dh, 5              
    mov dl, ballPos         ; ball position
    call Gotoxy             ; Move cursor to the position
    mov al, ' '             ; Clear the ball
    call WriteChar

    mov dh, 0               
    mov dl, 0
    call Gotoxy
    mov edx, OFFSET scoreStr   		;score string
    call WriteString
    mov eax, score
    call WriteDec
    jmp GameLoop            ; Repeat the game loop
	
;draw the new boundaries
DrawBoundaries:
    mov dh, 5
    mov dl, ballPos
    call Gotoxy
    mov al, 219
    call WriteChar

    mov eax, 100            ;Animation delay
    call Delay

    jmp UpdateBoundaries   
	
;update new boundaries
UpdateBoundaries:
    cmp direction, -1
    je UpdateRight
    jne UpdateLeft

UpdateLeft:
    mov al, ballPos
    mov leftBoundary, al   
    jmp NoKey

UpdateRight:
    mov al, ballPos
    mov rightBoundary, al   
    jmp NoKey
	
;end of game message
EndGame:
    mov dh, 12              ; Row for game over message
    mov dl, 0               ; Column for message
    call Gotoxy
    mov edx, OFFSET gameOverMsg
    call WriteString        
    call Crlf

    mov eax, 2000           ; Wait before exit
    call Delay
    exit

main ENDP
END main
