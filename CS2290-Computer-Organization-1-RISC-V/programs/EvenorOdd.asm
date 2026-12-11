INCLUDE Irvine32.inc

.data

    nums DWORD 5,8,13,4,20,15,7,2
    size DWORD LENGTHOF nums

    evenSum DWORD 0 
    oddSum DWORD 0 

.code
main PROC
     mov ESI, OFFSET nums
     mov ECX, size
     
LoopStart:
     mov EAX, [ESI]
     TEST EAX, 1 
     
     JZ StoreEven
     JMP StoreOdd
     
StoreEven:
     add EBX,EAX
     JMP NextNum
     
StoreOdd:
     add EDX,EAX
     
NextNum:
    add ESI, 4
    loop LoopStart
    
    ;display results
    mov EAX,EBX
    call WriteInt
    call Crlf
    
    mov EAX,EDX
    call WriteInt
    call Crlf
    
    exit
main ENDP
END main