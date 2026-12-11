INCLUDE Irvine32.inc

.data
maxSize = 20
sorted BYTE maxSize dup(0)
output BYTE "The array is as follows: ",0
output2 BYTE "array",0
output3 BYTE "location ",0
output4 BYTE "Sorted array:", 0
smallest BYTE 0
loopcounter DWORD 0
.code
main PROC
call randomize
mov edx, OFFSET output
call WriteString

mov ecx, maxSize
mov esi, 0
call Crlf
call Crlf
mov edx, OFFSET output2
call WriteString

L1:
call Crlf
mov edx, OFFSET output3
call WriteString

mov eax, esi
inc eax
call WriteDec

mov al, ' '
call WriteChar
mov al, '='
call WriteChar
mov al, ' ';
call WriteChar

mov eax, maxSize
call randomrange
inc eax
call writedec
mov sorted [esi], al
inc esi
loop L1

call crlf
mov edx, OFFSET output4
call WriteString

mov ecx, maxSize
sort:
mov loopcounter, ecx
cmp loopcounter, 1
je dont
call minimum
dont:
mov ecx, loopcounter
loop sort


call crlf
mov ecx, maxSize
mov esi,0





L2:
call Crlf
mov edx, OFFSET output3
call WriteString

mov eax, esi
inc eax
call WriteDec

mov al, ' '
call WriteChar
mov al, '='
call WriteChar
mov al, ' ';
call WriteChar

movzx eax, sorted[esi]
call WriteDec
inc esi
loop L2
    exit
main ENDP

minimum proc

mov esi, maxSize
sub esi, loopcounter
mov al, sorted[esi]
mov smallest, al
mov edx, esi
inc esi
dec ecx
max:
mov al, sorted[esi]
cmp al, smallest
jg next
mov sorted[edx], al
mov bl, smallest
mov sorted[esi], bl
mov smallest, al
next:
inc esi
loop max
ret
minimum endp

END main