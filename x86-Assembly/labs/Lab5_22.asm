INCLUDE Irvine32.inc
F0 EQU 0                   ; First Fibonacci number (F0)
F1 EQU 1                   ; Second Fibonacci number (F1)

.data
    inputmsg  BYTE "The Fibonacci sequence for the first 40 members is as follows:", 0
    outputmsg BYTE "Fibonacci number ", 0
    outputmsg1 BYTE "=", 0
	
    Array     DWORD 40 DUP(0)          ; Array to store the Fibonacci sequence
    result    DWORD 0                   ; To store the Fibonacci result

.code
main PROC
    call Clrscr

    ; Display initial message
    mov edx, OFFSET inputmsg
    call WriteString
    call Crlf

    ; Initialize the first two Fibonacci numbers
    mov eax, F0                    ; F0 = 0
    mov ebx, F1                    ; F1 = 1
    mov esi, OFFSET Array          ; Set esi to point to the start of Array

    ; Store the first two Fibonacci numbers using pointers
    mov [esi], eax                 ; Store F0 at Array[0]
    add esi, TYPE DWORD            ; Move esi to the next position (4 bytes ahead)
    mov [esi], ebx                 ; Store F1 at Array[1]
    add esi, TYPE DWORD            ; Move esi to the next position (for F2)

    ; Calculate remaining Fibonacci numbers
    mov ecx, 38                    ; 38 more numbers to calculate (total is 40)
Fibo_Loop:
    mov eax, [esi - 8]             ; Load fib(n-2) from 2 positions back
    mov ebx, [esi - 4]             ; Load fib(n-1) from 1 position back
    add eax, ebx                   ; fib(n) = fib(n-1) + fib(n-2)
    mov [esi], eax                 ; Store fib(n) at the current position
    add esi, TYPE DWORD            ; Move to the next position
    loop Fibo_Loop

    ; Reset pointer for display loop
    mov esi, OFFSET Array          ; Point esi back to start of Array
    mov ecx, 0                     ; Initialize counter to 0

Fibo_Done:
    mov edx, OFFSET outputmsg
    call WriteString
    mov eax, ecx                   ; Move current index to eax for printing
    call WriteDec
    mov edx, OFFSET outputmsg1
    call WriteString
    mov eax, [esi]                 ; Load the current Fibonacci number
    call WriteDec                  ; Display the number
    call Crlf                      ; New line
    inc ecx                        ; Increment counter
    add esi, TYPE DWORD            ; Move pointer to the next element in Array
    
    cmp ecx, 40                    ; Check if we've printed 40 numbers
    jl Fibo_Done                   ; If not, continue loop
    call Crlf 

    ; End program
    main ENDP
END main
