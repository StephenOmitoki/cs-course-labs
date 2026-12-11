INCLUDE Irvine32.inc

.data
col BYTE 30
row BYTE 12
score BYTE 255
scoreprmpt BYTE " Score: "
barrier_l BYTE 0
barrier_r BYTE 79
smileyface BYTE 1
blankspace BYTE 32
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
mov eax, 50
call Delay
call Gotoxy
mov al, blankspace
call ReadKey
cmp al, 'a'
je right_barrier
cmp al, ' '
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
mov eax, 50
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
mov bl, col
sub barrier_r, bl
cmp barrier_r, 1
je nobarrier
mov barrier_r, bl
mov al, 219
call writechar
jmp move_left
nobarrier:
inc col
inc bl
mov barrier_r, bl
jmp move_left


left_barrier:
mov bl, col
sub barrier_l, bl
cmp barrier_l, 255
je nobarrier1
mov barrier_l, bl
mov al, 219
call writechar
jmp move_right
nobarrier1:
dec col
dec bl
mov barrier_l, bl
jmp move_right



keyB:
    exit

main endp

display Proc
mov dl, 67
mov dh, 0
call Gotoxy
mov edx, OFFSET scoreprmpt
call WriteString
mov dl, 77
mov dh, 0
call Gotoxy
inc score
movzx eax, score
call writedec
ret
display endp
end main