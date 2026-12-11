INCLUDE Irvine32.inc

.data
    inputmsg BYTE "The array is as follows:", 0Dh, 0Ah, 0
    selectMsg BYTE "Which location do you wish to change: ", 0
    newline BYTE 0Dh, 0Ah, 0
    outputmsg BYTE "array", 0
    locationmsg BYTE "location ", 0
    equals BYTE " = ", 0

    sorted BYTE 2, 5, 9, 11, 23, 41, 57, 68, 71, 82, 85  ; Predefined sorted array

.code
main PROC
    call Clrscr

    ; Display initial array header
    mov edx, OFFSET inputmsg
    call WriteString
    call DisplayArray

    ; Prompt user for insertion index
    mov edx, OFFSET selectMsg
    call WriteString
    call ReadDec
    mov ecx, eax                  ; Store user-selected index in ecx

    ; Shift elements to the right starting from the selected index
    mov esi, LENGTHOF sorted - 1   ; Set esi to the last element
ShiftLoop:
    cmp esi, ecx                   ; Check if we reached the index
    jl ShiftDone                   ; Exit loop if esi < index
    mov al, sorted[esi - 1]        ; Load element at position (esi - 1)
    mov sorted[esi], al            ; Store it to position esi
    dec esi                        ; Move to the next element to shift
    jmp ShiftLoop

ShiftDone:
    mov sorted[ecx], 0             ; Set the selected index position to 0

    ; Display the updated array header
    call Crlf
    mov edx, OFFSET outputmsg
    call WriteString
    call Crlf
    call DisplayArray

    ; End program
    main ENDP

; DisplayArray procedure: Prints each element of the array with its index
DisplayArray PROC
    mov ecx, 0                     ; Reset index counter
    mov esi, OFFSET sorted         ; Set esi to the start of array
DisplayLoop:
    mov edx, OFFSET locationmsg
    call WriteString
    mov eax, ecx
    call WriteDec                  ; Display array index
    mov edx, OFFSET equals
    call WriteString
    movzx eax, BYTE PTR [esi]      ; Load current array element into eax
    call WriteDec                  ; Display array value
    call Crlf                      ; New line
    inc ecx                        ; Increment index counter
    inc esi                        ; Move to the next array element
    cmp ecx, LENGTHOF sorted
    jl DisplayLoop                 ; Repeat until end of array
    ret
DisplayArray ENDP
END main
