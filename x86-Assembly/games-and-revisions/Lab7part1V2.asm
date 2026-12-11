INCLUDE Irvine32.inc

.data
col BYTE 30       ; Start in the middle of the screen
smileyface BYTE 1
blankspace BYTE 32
direction BYTE 1  ; 1 for right, -1 for left
gameovr BYTE "GAME OVER!", 0
gameOverFlag BYTE 0       ; Flag for game over state
score WORD 0
boundaryLeft BYTE 0
boundaryRight BYTE 79
boundaryMarker BYTE 219



.code
InitGame PROC
    mov col, 30
    mov direction, 1 ; Initially move right
	mov score, 0
	mov boundaryLeft, 0
	mov boundaryRight, 79
    ret
InitGame ENDP

SetGameOver PROC
    mov gameOverFlag, 1
    ret
SetGameOver ENDP

GameLoop PROC
    call InitGame
L1:
    call HandleInput
    call MoveBall
    call CheckBoundary
    cmp gameOverFlag, 1
    je GameOverLabel
    jmp L1

GameOverLabel:
    call DisplayGameOver
GameLoop ENDP

HandleInput PROC
    ; Read keyboard input and update direction
    call ReadKey
    cmp al, 'a'    
    je UpdateScoreNdBoundaryLeft
    cmp al, 'l'    
    je UpdateScoreNdBoundaryRight
    cmp al, ' '    
    je PauseGame
    ret

UpdateScoreNdBoundaryLeft:
    inc score
    call DisplayScore
    mov al, col
    mov boundaryLeft, al    
    call DisplayBoundary
    mov direction, -1        
    ret

UpdateScoreNdBoundaryRight:
    inc score
    call DisplayScore
    mov al, col
    mov boundaryRight, al   
    call DisplayBoundary
    mov direction, 1         
    ret

SetGameOverCall:
	call SetGameOver
	ret
	
PauseGame:
    call ReadChar 
    cmp al, ' '   
    jne PauseGame 
    ret
HandleInput ENDP

DisplayScore PROC
    mov dl, 71
    mov dh, 3
    call Gotoxy
    movzx eax, score
    call WriteDec
    ret
DisplayScore ENDP

DisplayBoundary PROC
    mov dl, boundaryLeft
    mov dh, 14
    call Gotoxy
    mov al, boundaryMarker
    call WriteChar
	
	mov dl, boundaryRight
	mov dh, 14
	call Gotoxy
	mov al, boundaryMarker
	call WriteChar
	
    ret
DisplayBoundary ENDP

MoveBall PROC
    ; Erase the current position of the ball
    mov dl, col
    mov dh, 14
    call Gotoxy
    mov al, blankspace
    call WriteChar

    ; Calculate the new position
    movzx ebx, direction  ; Move direction into ebx and zero-extend it
    movzx eax, col        ; Move col into eax and zero-extend it
    add eax, ebx          ; Add direction to col
    mov col, al           ; Update col with the new position

    ; Draw the ball at the new position
    mov dl, col
    call Gotoxy
    mov al, smileyface
    call WriteChar

    ; Delay to control the speed of the ball
    mov eax, 50
    call Delay

    ret
MoveBall ENDP


CheckBoundary PROC
    movzx eax, col          
    movzx ebx, boundaryLeft  
    cmp eax, ebx
    jle SetGameOverCall
    movzx ebx, boundaryRight
    cmp eax, ebx
    jge SetGameOverCall
    ret

SetGameOverCall:
    call SetGameOver
    ret
CheckBoundary ENDP

DisplayGameOver PROC
    mov dl, col
    call Gotoxy
    mov al, blankspace
    call WriteChar

    mov dh, 14
    mov dl, 30
    call Gotoxy
    mov edx, OFFSET gameovr
    call WriteString
    ret
DisplayGameOver ENDP


main PROC
    call GameLoop
    exit
main ENDP
end main

