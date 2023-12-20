extern weave
extern read 
extern count
extern display
extern freeArray
extern malloc

section .data
; Variables for reverse
promptnum:    db "Enter a location value", 10, 0
promptactnum  equ $-promptnum

revanswer:    db "Current message", 10, 0
noedit        equ $-revanswer

editanswer:   db "Reversed", 10, 0
yesedit       equ $-editanswer

; Other variables used
promptmenu:   db "Encryption Menu Options", 10, 0
promptmenu_len    equ $-promptmenu

promptmenuone:     db "s - show current messages", 10, 0
promptmenuone_len  equ $-promptmenuone

promptmenutwo:     db "r - read new message", 10, 0
promptmenutwo_len  equ $-promptmenutwo

promptmenuthree:   db "e - transform", 10, 0
promptmenuthree_len equ $-promptmenuthree

promptmenufour:    db "p - print stats", 10, 0
promptmenufour_len equ $-promptmenufour

promptmenufive:    db "q - quit program", 10, 0
promptmenufive_len equ $-promptmenufive

promptoption:      db "enter option letter ->", 0
promptoption_len   equ $-promptoption

prompterror:       db "Invalid option! Try again!",10, 0
prompterror_len    equ $-prompterror

original_message: db 'This is the original message.', 0
original_message_len equ $-original_message

z_message: db "You found the easter egg!", 10, 0
z_message_len equ $-z_message


section .bss
; Variables for reverse
enteredStringLength resb 1
stringLength resb 1
enteredIndex resb 2
enteredReversePoint resb 1
reversePointInt resb 1
reversedString resb 99

; Other variables used
z_counter resb 1
array_str resq 10
userchoice resb 2
random1 resb 2
random2 resb 2

section .text

global main
main:
; Allocation 1
mov rdi, original_message_len
call malloc               
mov [array_str], rax
mov rsi, original_message         
mov rdi, rax              
call copyString                  

; Allocation 2
mov rdi, original_message_len        
call malloc                
mov [array_str + 8], rax
mov rsi, original_message         
mov rdi, rax              
call copyString 

; Allocation 3
mov rdi, original_message_len        
call malloc                
mov [array_str + 16], rax
mov rsi, original_message         
mov rdi, rax              
call copyString    

; Allocation 4
mov rdi, original_message_len        
call malloc                
mov [array_str + 24], rax
mov rsi, original_message         
mov rdi, rax              
call copyString  

; Allocation 5
mov rdi, original_message_len        
call malloc                
mov [array_str + 32], rax
mov rsi, original_message         
mov rdi, rax              
call copyString  

; Allocation 6
mov rdi, original_message_len        
call malloc                
mov [array_str + 40], rax
mov rsi, original_message         
mov rdi, rax              
call copyString    

; Allocation 7
mov rdi, original_message_len        
call malloc                
mov [array_str + 48], rax
mov rsi, original_message         
mov rdi, rax              
call copyString    

; Allocation 8
mov rdi, original_message_len        
call malloc                
mov [array_str + 56], rax
mov rsi, original_message         
mov rdi, rax              
call copyString  

; Allocation 9
mov rdi, original_message_len        
call malloc                
mov [array_str + 64], rax
mov rsi, original_message         
mov rdi, rax              
call copyString    

; Allocation 10
mov rdi, original_message_len        
call malloc                
mov [array_str + 72], rax
mov rsi, original_message         
mov rdi, rax              
call copyString


mainmenu:
; Outputs Menu options
mov rdi, 1
mov rax, 1
mov rsi, promptmenu
mov rdx, promptmenu_len
syscall

mov rdi, 1
mov rax, 1
mov rsi, promptmenuone
mov rdx, promptmenuone_len
syscall

mov rdi, 1
mov rax, 1
mov rsi, promptmenutwo
mov rdx, promptmenutwo_len
syscall

mov rdi, 1
mov rax, 1
mov rsi, promptmenuthree
mov rdx, promptmenuthree_len
syscall

mov rdi, 1
mov rax, 1
mov rsi, promptmenufour
mov rdx, promptmenufour_len
syscall

mov rdi, 1
mov rax, 1
mov rsi, promptmenufive
mov rdx, promptmenufive_len
syscall

mov rdi, 1
mov rax, 1
mov rsi, promptoption
mov rdx, promptoption_len
syscall

; Takes in users input
mov rdi, 0 
mov rax, 0        
mov rsi, userchoice   
mov rdx, 2        
syscall

inputValidation:
; Converts to upper if in lower case
cmp byte [userchoice], 'a'
jl runFunction
cmp byte [userchoice], 'z'
jg runFunction

convertToUpper:
sub byte [userchoice], 32
jmp runFunction

runFunction:
; Compare the input to each valid option (now in uppercase)
cmp byte [userchoice], 'S'
je displayCall
cmp byte [userchoice], 'R'
je readCall
cmp byte [userchoice], 'E'
je transform
cmp byte [userchoice], 'P'
je stats
cmp byte [userchoice], 'Q'
je exit

error:
; Check if input is 'Z'
mov al, [userchoice]
cmp al, 'Z'
je increment_z_counter

; Reset Z counter if input is not Z
mov byte [z_counter], 0
jmp display_error_message

increment_z_counter:
; Increments z
inc byte [z_counter]
; Checks if counter reached 4
cmp byte [z_counter], 4
jne display_error_message

; Output message for four Zs
mov rdi, 1
mov rax, 1
mov rsi, z_message
mov rdx, z_message_len
syscall
; Reset Z counter
mov byte [z_counter], 0
jmp mainmenu

display_error_message:
; Outputs error message then goes to menu
mov rdi, 1
mov rax, 1
mov rsi, prompterror
mov rdx, prompterror_len
syscall
jmp mainmenu

displayCall:
; Loads array so it can be passed through
; Calls function then goes back to menu
mov rdi, array_str
call display
jmp mainmenu

readCall:
; Outputs message telling user to input
; string index to change
mov rdi, 1
mov rax, 1
mov rsi, promptnum
mov rdx, promptactnum
syscall

; Reads the users input
mov rax, 0  
mov rdi, 0 
mov rsi, enteredIndex
mov rdx, 2
syscall

; Convert ASCII to integer and loads to rax
; then puts into r10
mov al, byte [enteredIndex]
sub al, '0'
mov r10b, al

; Converts r10 so it can be to access
; index in the array
movzx r10, r10b 
mov rsi, r10

; Loads array so it can be passed through
; Calls function then goes back to menu
mov rdi, array_str
xor rax, rax
call read
jmp mainmenu

stats:
; Outputs message telling user to input
; string index to change
mov rdi, 1
mov rax, 1
mov rsi, promptnum
mov rdx, promptactnum
syscall

; Reads the users input
mov rax, 0  
mov rdi, 0 
mov rsi, enteredIndex
mov rdx, 2
syscall

; Convert ASCII to integer and loads to rax
; then puts into r10
mov al, byte [enteredIndex]
sub al, '0'
mov r10b, al

; Converts r10 so it can be to access
; index in the array
movzx r10, r10b 
mov rsi, r10

; Loads array so it can be passed through
; Calls function then goes back to menu
mov rdi, array_str
xor rax, rax
call count
jmp mainmenu

transform:
; Outputs message telling user to input
; string index to change
mov rdi, 1
mov rax, 1
mov rsi, promptnum
mov rdx, promptactnum
syscall

; Reads the users input
mov rax, 0  
mov rdi, 0 
mov rsi, enteredIndex
mov rdx, 2
syscall

; Convert ASCII to integer and loads to rax
; then puts into r10
mov al, byte [enteredIndex]
sub al, '0'
mov r10b, al

; Converts r10 so it can be to access
; index in the array
movzx r10, r10b 
mov rsi, r10

; Selects and jumps to weave/reverse at
; random
rdtsc
mov rax, rdx
and rax, 1
jz stringReverseCall
jmp weaveCall

weaveCall:
xor rax, rax
mov rdi, r10
mov rsi, array_str
call weave
jmp mainmenu

stringReverseCall:
jmp weaveCall
call stringReverse

stringReverse:
; Keeps track of the start of array in r10
xor rax, rax
mov rax, r10         
shl rax, 3         
add rax, array_str
mov r10, [rax]
mov rsi, [rax]  

; Calls function which leaves length of function
; in rax
call strlen

; Saves the input length as it was left in rax
mov [enteredStringLength], rax
mov r15, rax

splitInput:
; outputs prompt asking user where to split
mov rax, 1
mov rdi, 1
mov rsi, promptnum
mov rdx, promptactnum
syscall

; reads in the users responce
mov rax, 0
mov rdi, 0
mov rsi, enteredReversePoint
mov rdx, 2
syscall

splitToInt:
; empties the registers being used
xor rax, rax
xor rsi, rsi
xor r8, r8
xor r9, r9

; sets registers to start points
mov rsi, enteredReversePoint
mov rax, 0
mov r8, 0
mov r9, 0

; Loads in first ascii character and converts to int
mov r8b, [rsi] ; moves charcter into rax
sub r8b, 48

inc rsi
mov r9b, [rsi]
cmp r9b, 10 ; check if ne
je oneCharacterInt 
jmp twoCharacterInt

oneCharacterInt:
add al, r8b
jmp completeSplitConvert

twoCharacterInt:
sub r9b, 48
imul r8, r8, 10
add al, r8b
add al, r9b
jmp completeSplitConvert

; assumption being made that max string size 
; is 99 characters so only accounts for this

completeSplitConvert:
mov [reversePointInt], al ; Store the right string length
mov r14, rax

checkers:
; checks to see if the number enetered is between 2 and length of string

;mov rcx, reversePointInt
;mov rbx, enteredStringLength
cmp r14, 1
jle splitInput

cmp r15, r14
jle splitInput

reverseLeft:
; clears registers
xor rdi, rdi
xor rsi, rsi
xor r8, r8
mov r8, 0

mov rdi, reversedString
mov rsi, r10
add r8, [reversePointInt]
add rsi, [reversePointInt]
dec rsi

leftLoop:
cmp r8, 0
je reverseRight

mov al, [rsi]
mov [rdi], al
dec rsi
dec r8
inc rdi
jmp leftLoop

reverseRight:
; clears registers
xor rax, rax
xor rsi, rsi
xor r8, r8
mov r8, 0

; moves variables back in
mov rsi, r10
add rsi, r15
dec rsi
mov r8, r15
inc rdi
mov r13, 10

rightLoop:
cmp r8, r14
je print

cmp r13, [rsi]
je atNewLine

mov al, [rsi]
mov [rdi], al
dec rsi
dec r8
inc rdi
jmp rightLoop

atNewLine:
dec rsi
dec r8
inc rdi
jmp rightLoop

print:
mov rax, 1
mov rdi, 1
mov rsi, revanswer
mov rdx, noedit
syscall

xor rax, rax
xor rdi, rdi
xor rsi, rsi
xor rdx, rdx
mov rsi, 0

mov rax, 1
mov rdi, 1
mov rsi, r10
mov rdx, 99
syscall

xor rax, rax
xor rdi, rdi
xor rsi, rsi
xor rdx, rdx
mov rsi, 0

mov rax, 1
mov rdi, 1
mov rsi, editanswer
mov rdx, yesedit
syscall

xor rax, rax
xor rdi, rdi
xor rsi, rsi
xor rdx, rdx
mov rsi, 0

mov rax, 1
mov rdi, 1
mov rsi, reversedString
mov rdx, enteredStringLength
dec rdx
syscall

copyString:
    byteCopyLoop:
    mov al, [rsi]
    mov [rdi], al      
    inc rsi
    inc rdi
    test al, al        
    jnz byteCopyLoop
    ret

strlen:
    ; rsi: address of the string
    xor rax, rax

    loopLabel:
        cmp byte [rsi], 0       
        je doneLabel             
        inc rax               
        inc rsi     
        jmp loopLabel

    doneLabel:
        ret
exit:
mov rdi, array_str
call freeArray
mov rax, 60
xor rdi, rdi
syscall