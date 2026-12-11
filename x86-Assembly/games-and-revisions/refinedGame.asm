INCLUDE Irvine32.inc

.data
col BYTE 30       ; Start in the middle of the screen
smileyface BYTE 1
blankspace BYTE 32
direction BYTE 1  ; 1 for right, -1 for left
gameovr BYTE "GAME OVER!", 0
gameOverFlag BYTE 0       ; Flag for game over state

.code
InitGame PROC
    mov col, 30
    mov direction, 1 ; Initially move right
    ret
InitGame ENDP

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
    je MoveLeft
    cmp al, 'l'    
    je MoveRight
    cmp al, ' '    
    je PauseGame
    ret

MoveLeft:
    mov direction, -1
    ret

MoveRight:
    mov direction, 1
    ret

PauseGame:
    call ReadChar 
    cmp al, ' '   
    jne PauseGame 
    ret
HandleInput ENDP

MoveBall PROC
    mov dl, col
    mov dh, 14
    call Gotoxy
    mov al, blankspace
    call WriteChar

    mov bl, direction
    add bl, byte ptr col
    mov col, bl

    mov dl, col
    call Gotoxy
    mov al, smileyface
    call WriteChar
	mov eax, 50
    call Delay 
    ret
MoveBall ENDP

CheckBoundary PROC
    cmp col, 0
    je SetGameOver
    cmp col, 79
    je SetGameOver
    ret

SetGameOver:
    mov gameOverFlag, 1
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

