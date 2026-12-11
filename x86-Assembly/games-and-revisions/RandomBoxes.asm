INCLUDE Irvine32.inc

.data

top_left BYTE 201
top_mid BYTE 205
top_right BYTE 187
boxmid BYTE 186
bottom_left BYTE 200
bottom_mid BYTE 205
bottom_right BYTE  188

wid BYTE 0
leng BYTE 0
row BYTE 0
col BYTE 0
x BYTE 0
y BYTE 0

.code
top PROC
mov al, top_left
call writechar

movzx eax, x
call RandomRange
mov wid, al
inc wid
movzx ecx, wid
l1:
mov al, top_mid
call writechar
loop l1

mov al, top_right
call writechar
ret
top endp

side proc
movzx eax, y
call RandomRange
mov leng, al
inc leng
mov bh,0
movzx ecx, leng
l1:
mov dh, row
mov dl, col
inc dh
add dh,bh
call Gotoxy
mov al, boxmid
call writechar
add dl,wid
inc dl
call Gotoxy
mov al, boxmid
call writechar
inc bh
loop l1

ret
side endp

bottom proc

mov dh, row
mov dl, col
add dh, leng
call Gotoxy
mov al, bottom_left
call writechar

movzx ecx, wid
l1:
mov al, bottom_mid
call writechar
loop l1
mov al, bottom_right
call writechar
ret
bottom endp


main PROC
call Randomize
mov ECX, 100
l1:
mov eax, 23
call RandomRange
mov row, al  


mov eax, 76
call RandomRange
mov col, al  

mov dh, row
mov dl, col
call Gotoxy

mov al, 24
sub al, row
mov y, al

mov ah, 77
sub ah, col
mov x, ah
mov esi, ecx
mov eax, 256

call top

call side

call bottom
mov ecx,esi

mov eax, 1000
call Delay
call Clrscr
loop l1


mov dh, 24
mov dl, 0
call Gotoxy
call WaitMsg
call Clrscr

exit
main ENDP

END main
