INCLUDE Irvine32.inc

.data
maxSize=20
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
call findmin

mov eax, maxSize
sub eax, loopcounter
mov bl, smallest
mov bh, sorted [eax]
mov sorted[edi], bh
mov sorted[eax], bl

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

findmin proc
;you dont need to declare to ecx
mov al, sorted[maxSize-1]
mov smallest, al
mov esi, maxSize-1
mov edi, maxSize-1
min:
mov al, sorted[esi]
cmp al, smallest
jg skip
mov smallest, al
mov edi, esi
skip:
dec esi
loop min
ret
findmin endp

END main