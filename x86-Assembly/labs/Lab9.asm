INCLUDE Irvine32.inc

.data
    smiley          BYTE 40h              ; Smiley face character
    smileyPos       BYTE 0                ; Starting position of the smiley
    ballRow         BYTE 12               ; Starting row position of the ball (middle row)
	ballColumn      BYTE 40               ; Starting column position of the ball
    direction       BYTE 1                ; 1 for right, -1 for left
    isPaused        BYTE 0                ; 0 for running, 1 for paused
    leftBoundary    BYTE 0                ; Initial left boundary
    rightBoundary   BYTE 79               ; Initial right boundary
    score           DWORD 0 
    points          DWORD 300             ; Points remaining in the bank
    perfectBounces  BYTE 0                ; Counter for perfect bounces (max 10)
    gameSpeed       DWORD 100             ; Base speed value
    difficulty      BYTE 1                ; 1=Easy, 2=Medium, 3=Hard
    menuPos         BYTE 0                ; Current menu position
   
    ; Menu strings
    titleMsg        BYTE "Select Difficulty:", 0
    easyMsg         BYTE "Easy", 0
    mediumMsg       BYTE "Medium", 0
    hardMsg         BYTE "Hard", 0
    selectorMsg     BYTE "->", 0
	
	 ; Game messages
    gameOverMsg     BYTE "Game Over, You have hit a boundary. ", 0
    scoreMsg        BYTE "Score: ", 0    
    pointsMsg       BYTE "Points Remaining: ", 0
    left            BYTE "Tap A to move LEFT", 0
    right           BYTE "Tap L to move RIGHT", 0
    pausse          BYTE "Tap spacebar to PAUSE", 0
    escMsg          BYTE "Press ESC to exit", 0
	

.code
main PROC
    call ShowDifficulty     ; Show difficulty selection menu first
    mov ecx, 80             ; Maximum screen width (80 columns)
    call Clrscr             ; Clear screen before starting game
    call crlf

    ; Display messages
    mov edx, OFFSET right  
    call WriteString
    call crlf
   
    mov edx, OFFSET left  
    call WriteString
    call crlf

    mov edx, OFFSET pausse
    call WriteString
    call crlf
   
    mov edx, OFFSET escMsg
    call WriteString
    call crlf

GameLoop:
    call DrawBoundaries       ; Draw boundaries
    call ReadKey              ; Read key press
    jz   NoInput              ; If no key, continue the loop
   
    cmp al, 1Bh              ; Check for ESC key
    je EndGame               ; End game if ESC pressed

    cmp al, 61h               ; Check if 'A' is pressed (left)
    jne CheckRightKey         ; If not 'A', check 'L'
    cmp direction, 1      ; If moving right, change to left
    jne NoInput
    mov direction, -1
    call CalculateLeftPoints  ; Calculate points for left bounce
    inc score          ; Increment score
    jmp DrawSmiley

CheckRightKey:
    cmp al, 6Ch               ; Check if 'L' is pressed (right)
    jne CheckPauseKey         ; If not 'L', check for space
    cmp direction, -1     ; If moving left, change to right
    jne NoInput
    mov direction, 1
    call CalculateRightPoints ; Calculate points for right bounce
    inc score          ; Increment score
    jmp DrawSmiley

CheckPauseKey:
    cmp al, 20h               ; Check if spacebar is pressed
    jne NoInput               ; If not space, continue
    xor isPaused, 1         ; Toggle pause state

NoInput:
    cmp isPaused, 1         ; If paused, skip movement
    je DrawSmiley

    movzx eax, direction  ; Update position
    movzx ebx, ballColumn
    add bl, al
    mov ballColumn, bl        ; Update ball position

    movzx eax, ballColumn     ; Check boundaries
    movzx ebx, leftBoundary       ; Zero-extend leftEdge
    cmp eax, ebx              ; Compare ballColumn to leftEdge
    je EndGame

    movzx ecx, rightBoundary      ; Zero-extend rightEdge
    cmp eax, ecx              ; Compare ballColumn to rightEdge
    je EndGame

    cmp points, 0          ; Check if point bank is depleted
    jle EndGame               ; End game if points are 0 or less

DrawSmiley:
    mov dh, 5               ; Draw smiley in the correct position
    mov dl, ballColumn
    call Gotoxy
    mov al, smiley
    call WriteChar

    ; Apply speed based on difficulty
    mov eax, gameSpeed
    cmp difficulty, 1        ; Easy mode
    je ApplyDelay
    cmp difficulty, 2        ; Medium mode
    jne HardMode
    shr eax, 1              ; Divide speed by 2 for medium
    jmp ApplyDelay

HardMode:
    shr eax, 2              ; Divide speed by 4 for hard

ApplyDelay:
    call Delay

    mov dh, 5                ; Clear smiley from the current position
    mov dl, ballColumn
    call Gotoxy
    mov al, ' '
    call WriteChar

    mov dh, 0                ; Display score
    mov dl, 0
    call Gotoxy
    mov edx, OFFSET scoreMsg
    call WriteString
    mov eax, score
    call WriteDec
    call crlf

    mov dh, 0                ; Display points remaining
    mov dl, 55
    call Gotoxy
    mov edx, OFFSET pointsMsg
    call WriteString
    mov eax, points
    call WriteDec
    jmp GameLoop             ; Repeat the game loop

;Difficulty Menu
ShowDifficulty PROC
    call Clrscr
   
MenuLoop:
    mov dh, 10
    mov dl, 0
    call Gotoxy
    mov edx, OFFSET titleMsg
    call WriteString
    call Crlf
   
    ; Draw menu items
    mov dh, 12
    mov dl, 0
    call Gotoxy
    movzx eax, menuPos
    cmp al, 0
    jne EasyMode
    mov edx, OFFSET selectorMsg
    call WriteString

EasyMode:
    mov edx, OFFSET easyMsg
    call WriteString
    call Crlf
    mov dh, 13
    mov dl, 0
    call Gotoxy
    movzx eax, menuPos
    cmp al, 1
    jne MediumMode
    mov edx, OFFSET selectorMsg
    call WriteString

MediumMode:
    mov edx, OFFSET mediumMsg
    call WriteString
    call Crlf
    mov dh, 14
    mov dl, 0
    call Gotoxy
    movzx eax, menuPos
    cmp al, 2
    jne HardMode
    mov edx, OFFSET selectorMsg
    call WriteString

HardMode:
    mov edx, OFFSET hardMsg
    call WriteString
    call ReadKey
    jz MenuLoop
    cmp ah, 48h              ; Up arrow to choose mode
    jne CheckDown
    cmp menuPos, 0
    je MenuLoop
    dec menuPos
    jmp MenuLoop
   
CheckDown:
    cmp ah, 50h              ; Down arrow to choose mode
    jne CheckEnter
    cmp menuPos, 2
    je MenuLoop
    inc menuPos
    jmp MenuLoop
   
CheckEnter:
    cmp ah, 1Ch              ; Enter key to enter mode selection
    jne MenuLoop
 ; Set difficulty based on selection
    mov al, menuPos
    inc al                   ; Convert 0-based to 1-based
    mov difficulty, al
    ret
ShowDifficulty ENDP
 
CalculateLeftPoints PROC ;points calculations
    movzx eax, ballColumn
    movzx ebx, leftBoundary
    sub ebx, eax             ; Calculate the distance to the left boundary
    call DeductPoints        ; Call DeductPoints to subtract points
    ret
CalculateLeftPoints ENDP

CalculateRightPoints PROC
    ; Calculation for right bounce points
    movzx eax, ballColumn
    movzx ebx, rightBoundary
    sub eax, ebx             ; Calculate the distance to the right boundary
    call DeductPoints        ; Call DeductPoints to subtract points
    ret
CalculateRightPoints ENDP

DeductPoints PROC
    cmp ebx, 0                ; Check if the distance is 0 (perfect bounce)
    jne PointsSubtract        ; If not zero, subtract points
   
    ; Perfect bounce handling
    movzx eax, perfectBounces
    cmp al, 10               ; Check if already at max perfect bounces
    jge BoundaryUpdate       ; Skip increment if at max
    inc perfectBounces       ; Increment perfect bounce counter
    jmp BoundaryUpdate

PointsSubtract:
    sub points, ebx        ; Subtract the distance from pointBank

BoundaryUpdate:
    call DrawBoundaries       ; Redraw the boundaries with updated positions
    cmp direction, -1     ; Check if moving left
    je UpdateRightEdge        ; If moving left, update the right boundary
    jne UpdateLeftEdge        ; If moving right, update the left boundary


UpdateLeftEdge:
    mov al, ballColumn        ; Update the left boundary
    mov leftEdge, al
    ;sub pointBank, ebx
    ret

UpdateRightEdge:
    mov al, ballColumn        ; Update the right boundary
    mov rightBoundary, al
    ;sub pointBank, ebx
    ret
DeductPoints ENDP

DrawBoundaries PROC
    movzx ecx, perfectBounces ; Get number of perfect bounces for wall height
    add cl, 1                 ; Minimum height of 1
   
DrawLeftWall:
    push ecx                  ; Save loop counter
    mov dh, 6                ; Center row
    sub dh, cl               ; Move up based on current height
    mov dl, leftBoundary         ; Left boundary column
    call Gotoxy
    mov al,  219             ; Character for the boundary
    call WriteChar
   
   
    pop ecx                  ; Restore loop counter
    loop DrawLeftWall
   
    movzx ecx, perfectBounces ; Reset counter for right wall
    add cl, 1                 ; Minimum height of 1
   
DrawRightWall:
    push ecx
    mov dh, 6                ; Center row
    sub dh, cl               ; Move up based on current height
    mov dl, rightBoundary        ; Right boundary column
    call Gotoxy
    mov al,  219             ; Character for the boundary
    call WriteChar
   
    pop ecx
    loop DrawRightWall
   
    ret
DrawBoundaries ENDP

EndGame:
    mov dh, 12               ; Row for end game message
    mov dl, 0                ; Column for message
    call Gotoxy
    mov edx, OFFSET gameOverMsg
    call WriteString        
    mov edx, OFFSET scoreMsg
    call WriteString
    mov eax, score
    call WriteDec
    call crlf

    mov eax, 2000            ; Wait before exit
    call Delay
    exit

main ENDP

END main
