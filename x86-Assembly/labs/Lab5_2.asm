
INCLUDE Irvine32.inc
F0 EQU 0                   ; First Fibonacci number (F0)
F1 EQU 1                   ; Second Fibonacci number (F1)

.data
    inputmsg  BYTE "The Fibonacci sequence for the first 40 members is as follows:", 0
    outputmsg BYTE "Fibonacci number ", 0
	outputmsg1 BYTE "=", 0
	
    Array     DWORD 40 DUP(0)               ; To store the user input (desired Fibonacci number)
    result    DWORD 0               ; To store the Fibonacci result
    ;val DWORD 0
.code
main PROC
    call Clrscr

   
    mov edx, OFFSET inputmsg
    call WriteString
	call Crlf
    ;call ReadDec
    ;mov val, eax         

    ; Initialize the first two Fibonacci numbers
    mov eax, F0          ; F0=0
    mov ebx, F1           ; F1 = 1
    mov edi,0 

    mov[Array+edi],eax
    add edi,4
    mov[Array+edi],ebx
    add edi,4

mov ecx,39  ;its not 40 since i already have two values stored
Fibo_Loop:
        mov eax, [Array + edi - 8]  ; Load fib(n-2)
        mov ebx, [Array + edi - 4]  ; Load fib(n-1)
        add eax, ebx                ; fib(n) = fib(n-1) + fib(n-2)
        mov [Array + edi], eax      ; Store fib(n) in the array
        add edi, 4                     ; Move to the next index
        loop Fibo_Loop

mov ecx, 0      ; Initialize counter to 0
mov edi, 0      ; Initialize index for array access

Fibo_Done:
    mov edx, OFFSET outputmsg
    call WriteString
    mov eax, ecx    ; Move current index to eax for printing
    call WriteDec
    mov edx, OFFSET outputmsg1
    call WriteString
    mov eax, [Array + edi]   ; Load the current Fibonacci number
    call WriteDec            ; Display the number
    call Crlf                ; New line
    inc ecx                  ; Increment counter
    add edi, 4               ; Move to the next element in the array
    
    cmp ecx, 41              ; Check if we've printed 40 numbers
    jl Fibo_Done             ; If not, continue loop
    call Crlf 
              

    ; End program
    main ENDP
END main
