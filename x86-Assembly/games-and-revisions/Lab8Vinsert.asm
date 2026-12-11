INCLUDE Irvine32.inc

.data
arrSize EQU 30
sorted BYTE arrSize dup(?)
step DWORD 0
swapFlag BYTE 0 ; Flag to indicate if a swap has occurred
comma BYTE ", ", 0
stepPrompt BYTE "STEP ", 0
arrayLabel BYTE ": array ", 0

.code
main PROC
    call Randomize

    ; Generate random array
    mov ecx, arrSize
    mov esi, 0
    L1:
        mov eax, arrSize
        call RandomRange
        inc eax
        mov sorted[esi], al
        inc esi
        loop L1

    ; Insertion sort with step tracking
    mov ecx, 1 ; Start from the second element
    L2:
        mov esi, ecx
        movzx eax, sorted[esi]
        dec esi
        mov swapFlag, 0 ; Reset swap flag
    L3:
        cmp esi, -1
        jle Insert
        movzx edx, sorted[esi]
        cmp eax, edx
        jge Insert
        mov sorted[esi + 1], dl
        dec esi
        mov swapFlag, 1 ; Set swap flag
        jmp L3
    Insert:
        mov sorted[esi + 1], al
        cmp swapFlag, 1
        jne SkipPrint
        inc step
        push ecx  ; Save loop counter
        call PrintArray
        pop ecx   ; Restore loop counter
        SkipPrint:
        inc ecx
        cmp ecx, arrSize
        jl L2

    exit
main ENDP

; Procedure to print array with step
PrintArray PROC
    pushad  ; Save all registers

    mov edx, OFFSET stepPrompt
    call WriteString
    mov eax, step
    call WriteDec
    mov edx, OFFSET arrayLabel
    call WriteString

    mov ecx, arrSize
    mov esi, 0
    printLoop:
        movzx eax, sorted[esi]
        call WriteDec
        inc esi
        cmp esi, arrSize
        je endPrint
		
		
        mov edx, OFFSET comma
        call WriteString
        
		mov al, comma
		call writechar
		
		jmp printLoop
    endPrint:
        call Crlf
        call Crlf

    popad  ; Restore all registers
    ret
PrintArray ENDP

END main
