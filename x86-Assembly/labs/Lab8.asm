INCLUDE Irvine32.inc


.data
    smiley          BYTE 40h    ; Smiley face character
    smileyPos       BYTE 0      ; Starting position of the smiley
    ballRow         BYTE 12     ; Starting row position of the ball (middle row)
    direction       BYTE 1      ; 1 for right, -1 for left
    isPaused        BYTE 0      ; 0 for running, 1 for paused
    leftBoundary    BYTE 0      ; Initial left boundary
    rightBoundary   BYTE 79     ; Initial right boundary
    score           DWORD 0  
    gameOverMsg     BYTE "Game Over, You have hit a boundary. ", 0
    scoreStr        BYTE "Bounces: ", 0      
    left            BYTE "Tap A to move LEFT", 0
    right           BYTE "Tap L to move RIGHT", 0   
    pausse          BYTE "Tap spacebar to PAUSE", 0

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
    call ReadKey           ; Read key press
    jz   NoKey             ; If no key pressed, continue

   ; Process key input
    cmp ah, 1Eh           ; Compare with 'A' key
    jne CheckL             ; If not 'A', check 'L'
    cmp direction, 1       ; If moving right
    jne NoKey              ; If not moving right, ignore
    mov direction, -1      ; Change direction to left
    inc score
    jmp DrawBoundaries

CheckL:
    cmp ah, 26h           ; Compare with 'L' key
    jne CheckSpace         ; If not 'L', check for space
    cmp direction, -1      ; If moving left
    jne NoKey              ; If not moving left, ignore
    mov direction, 1       ; Change direction to right
    inc score
    jmp DrawBoundaries

CheckSpace:
    cmp dx, 20h           ; Compare with spacebar
    jne NoKey              ; If not space, continue
    xor isPaused, 1        ; used for flipping the switch that pauses/starts the game

NoKey:
    cmp isPaused, 1        ; If paused, skip movement
    je DrawSmiley
	
	;call ClrScr            ; Clear the screen
	
    movzx eax, direction
    movzx ebx, smileyPos
    
    add bl, al
    mov smileyPos, bl        ; Update smiley position
	
    mov al, leftBoundary    
    mov bl, rightBoundary   

    cmp smileyPos, al        ; Check for left boundary
    je EndGame
    cmp smileyPos, bl       ; Check for right boundary
    je EndGame

DrawSmiley:
    mov dh, 5               
    mov dl, smileyPos       ;Column is ball position
    call Gotoxy             ; Move cursor to the position
    mov al, smiley          ; Display the ball (smiley)
    call WriteChar

    mov eax, 100            ; delay for animation
    call Delay

    mov dh, 5              
    mov dl, smileyPos         ; ball position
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
    mov dl, smileyPos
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
    mov al, smileyPos
    mov leftBoundary, al   
    jmp NoKey
	

	
UpdateRight:
    mov al, smileyPos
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
