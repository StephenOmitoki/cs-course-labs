INCLUDE Irvine32.inc

.code
main PROC
    ; Request the Fibonacci index from the user
    call Clrscr
    mov edx, OFFSET prompt_msg
    call WriteString        ; Ask the user for the Fibonacci number
    call ReadInt            ; Read the user's input into EAX
    mov ecx, eax            ; Store the user's input in ECX (n value)
    
    ; Initialize registers for Fibonacci calculation
    mov eax, 1              ; EAX = Fib(1) = 1
    mov ebx, 1              ; EBX = Fib(2) = 1
    mov edx, 2              ; EDX = Counter starting at Fib(3)

    cmp ecx, 2              ; If the requested Fibonacci number is 1 or 2
    jle done                ; Jump to done if n <= 2 (result is 1)

fib_loop:
    ; EAX = Fib(n-2), EBX = Fib(n-1)
    ; Calculate Fib(n)
    add eax, ebx            ; EAX = Fib(n) = Fib(n-1) + Fib(n-2)
    
    ; Shift the values for the next iteration
    xchg eax, ebx           ; EBX = Fib(n), EAX = Fib(n-1) now
    inc edx                 ; Move to the next Fibonacci index (n = n + 1)
    
    cmp edx, ecx            ; Compare counter with the requested Fibonacci number
    jl fib_loop             ; If EDX < ECX, repeat the loop

done:
    ; Output the Fibonacci value in EBX (Fib(n))
    mov eax, ebx            ; Move the result to EAX for output
    mov edx, OFFSET result_msg
    call WriteString        ; Output "Fibonacci value = "
    call WriteInt           ; Output the result in EAX
    call Crlf               ; Move to the next line
    
    exit                    ; Exit the program
main ENDP

.data
prompt_msg BYTE "Which Fibonacci number do you wish: ", 0
result_msg BYTE "Fibonacci value = ", 0

END main
