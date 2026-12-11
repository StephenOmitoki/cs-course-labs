INCLUDE Irvine32.inc

.data
col BYTE 30
row BYTE 12
bank BYTE 50
score BYTE 255
count byte 0
point BYTE "points: ",0
line BYTE "point bank: ",0
bankclear BYTE "    ",0
prev BYTE 0
barrier_l BYTE 0
barrier_r BYTE 79
smileyface BYTE 1
blankspace BYTE 32
escape byte 27
.code
main proc

right:
call move_right
left:
call move_left
jmp right

move_right:
call display

inc col
mov ECX, 79
l1:
mov dl, col
mov dh, row
call Gotoxy

mov al, smileyface
call Writechar
call gotoxy
mov eax, 150
call Delay
call Gotoxy
mov al, blankspace
call ReadKey
cmp al, 'a'
je right_barrier
cmp al, ' '
je keyB
cmp al, escape
je keyB
mov al, blankspace
call Writechar
add col,1
mov bl, barrier_r
cmp col, bl
je keyB

loop l1


move_left:
call display

dec col
mov ECX, 79
l2:
mov dl, col
mov dh, row
call Gotoxy

mov al, smileyface
call Writechar
call Gotoxy
mov eax, 150
call Delay
call Gotoxy
mov al, blankspace
call readkey
cmp al, 'l'
je left_barrier
cmp al, ' '
je keyB
mov al, blankspace
call Writechar
dec col
mov bl, barrier_l
cmp col, bl
je keyB

loop l2

right_barrier:
mov bl, barrier_r
mov prev, bl ;saving the previous barrier value
mov bl, col
sub barrier_r, bl
cmp barrier_r, 1 ;checking if its a perfect bounce
je nobarrier
mov barrier_r, bl
sub prev, bl
mov bl, prev ;calculating the duducting points
sub bank, bl
cmp bank, 0
jl keyB
mov count, 0
mov al, 219
call writechar
jmp move_left
nobarrier:
inc count
inc col
inc bl
mov barrier_r, bl
cmp count, 10
jg skip
movzx ecx, count
mov bl, 1
mov dh, row
mov dl, barrier_r
mov al, 219
l3:
mov dh, row
sub dh, bl
call gotoxy
call writechar
mov dh, row
add dh, bl
call gotoxy
call writechar
inc bl
loop l3
skip:
jmp move_left


left_barrier:
mov bl, barrier_l
mov prev, bl ;saving the previous barrier value
mov bl, col
sub barrier_l, bl
cmp barrier_l, 255
je nobarrier1
mov barrier_l, bl
sub bl, prev
sub bank, bl
cmp bank, 0
jl keyB
mov count, 0
mov al, 219
call writechar
jmp move_right
nobarrier1:
inc count
dec col
dec bl
mov barrier_l, bl
cmp count, 10
jg skip1
movzx ecx, count
mov dl, barrier_l
mov dh, row
mov bl, 1
mov al, 219
l4:
mov dh, row
sub dh, bl
call gotoxy
call writechar
mov dh, row
add dh, bl
call gotoxy
call writechar
inc bl
loop l4
skip1:
jmp move_right



keyB:
call ReadChar 
    cmp al, ' '   
    jne pause_game
    exit

main endp

display Proc
    mov dl, 0
    mov dh, 0
    call Gotoxy
    mov edx, offset point
    call writestring
    inc score
    movzx eax, score
    call writedec
    mov dl, 62
    mov dh, 0
    call gotoxy
    mov edx, offset line
    call writestring
mov edx, offset bankclear
call writestring
mov dl, 76
mov dh, 0
call gotoxy
movzx eax, bank
    call writedec
    ret

display endp
end main