INCLUDE Irvine32.inc

.data
arrSize = 20
sorted BYTE arrSize dup(0)
prompt BYTE "The array is as follows: ",0
prompt2 BYTE "array",0
locprompt BYTE "location ",0
prompt3 BYTE "Sorted array:", 0
biggest BYTE 0
loopcounter DWORD 0
.code
main PROC
call randomize
mov edx, OFFSET prompt
call WriteString

mov ecx, arrSize
mov esi, 0
call Crlf
call Crlf
mov edx, OFFSET prompt2
call WriteString

L1:
call Crlf
mov edx, OFFSET locprompt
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

mov eax, arrSize
call randomrange
inc eax
call writedec
mov sorted [esi], al
inc esi
loop L1

call crlf
mov edx, OFFSET prompt3
call WriteString

mov ecx, arrSize
insertsort:
mov loopcounter, ecx
cmp loopcounter, 1
je dont
call findmin

dont:
mov ecx, loopcounter
loop insertsort


call crlf
mov ecx, arrSize
mov esi,0




L2:
call Crlf
mov edx, OFFSET locprompt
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
mov esi, arrSize
sub esi, loopcounter
inc esi
insertsort:
mov al, sorted[esi]
cmp al, sorted[esi-1]
jg done
mov ah, sorted[esi-1]
mov sorted[esi], ah
mov sorted[esi-1], al
dec esi
cmp esi, 0
je done
jmp insertsort


done:
ret
findmin endp

END main