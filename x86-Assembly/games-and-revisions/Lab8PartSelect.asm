INCLUDE Irvine32.inc

.data
arrSize EQU 30
sorted BYTE arrSize dup(?)
step DWORD 0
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

    ; Selection sort with step tracking
    mov ecx, 0 ; Start from the first element
    L2:
        mov esi, ecx
        mov ebx, esi ; Store the index of the current minimum
        inc esi
    L3:
        cmp esi, arrSize
        jge Swap ; Go to swap if end of array is reached
        movzx eax, sorted[esi]
        movzx edx, sorted[ebx]
        cmp eax, edx
        jge Continue
        mov ebx, esi ; Update the index of the current minimum
    Continue:
        inc esi
        jmp L3
    Swap:
        cmp ebx, ecx
        je SkipSwap ; Skip swap if current minimum is at the correct position
        ; Swap elements at ecx (current position) and ebx (minimum element)
        mov al, sorted[ebx]
        mov dl, sorted[ecx]
        mov sorted[ecx], al
        mov sorted[ebx], dl
        SkipSwap:
        ; Print array after each iteration
        inc step
        push ecx  ; Save loop counter
        call PrintArray
        pop ecx   ; Restore loop counter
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
        movzx eax, byte ptr sorted[esi]
        call WriteDec
        inc esi
        cmp esi, arrSize
        je endPrint
        mov edx, OFFSET comma
        call WriteString
        jmp printLoop
    endPrint:
        call Crlf
        call Crlf

    popad  ; Restore all registers
    ret
PrintArray ENDP

END main
