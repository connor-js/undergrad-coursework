section .data

prompttext:   db "Please enter the text", 10, 0
promptacttext equ $-prompttext

promptnum:    db "Enter a number between 2 and the total number of characters in the string", 10, 0
promptactnum  equ $-promptnum

section .bss

enteredString resb 99
enteredStringLength resb 1
enteredReversePoint resb 1
reversePointInt resb 1
leftString resb 99
leftStringLength resb 1
rightString resb 99
rightStringLength resb 1

section .text

global main
main:

stringInput:
; outputs prompt telling user to enter string
mov rax, 1
mov rdi, 1
mov rsi, prompttext
mov rdx, promptacttext
syscall

; reads in the users responce
mov rax, 0
mov rdi, 0
mov rsi, enteredString
mov rdx, 99
syscall

; Saves the input length as it was left in rax
mov [enteredStringLength], rax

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

splitInputToInt:
; empties registers being used
xor rax, rax
xor rdi, rdi
xor rsi, rsi
xor rdx, rdx

; load start of integer list into rsi
mov rsi, enteredReversePoint

convertLoop:
mov al, [rsi] ; moves int into al
cmp al, 10 ; checks if at newline
je convertDone ; continues to next part of program
sub al, 48 ; converts ascii to int form
imul rax, rax, 10 ; multiplies current number by 10
add rax, al ; adds new number
inc rsi; increments to next ascii number
jmp convertLoop ; restarts loop

convertDone:
mov [reversePointInt], al; stores the result

; clears registers
xor rax, rax ;
xor r10, r10;

; Peforms caclcualtions and stores lengths for left and right string
mov al, [reversePointInt]
mov [leftStringLength], al
mov r10b, [enteredStringLength]
dec r10b; removes end line wich is not needed
sub r10b, al
mov [rightStringLength], r10b

stringSplit:
; empties registers being used
xor rdi, rdi
xor rsi, rsi
xor rax, rax
xor rcx, rcx
xor rdx, rdx

mov rax, 1
mov rdi, 1
mov rsi, enteredString
mov rdx, enteredStringLength
xor r10, r10
syscall

mov rsi, enteredString ; points rsi to start of revString
mov rdi, leftString ; points rdi to start of left string
mov rdx, reversePointInt ; sets rax to number of characters in that will be reversed

leftCopy:
cmp rdx, 0
je leftCopyComplete
dec rdx
mov al, [rsi] ; Move a byte from source to AL
mov [rdi], al ; Move AL to destination
inc rsi ; Increment source pointer
inc rdi ; Increment destination pointer
jmp leftCopy

leftCopyComplete:
mov byte [rdi], 0 ; adds a null terminal
mov rdi, rightString

rightCopy:
mov al, [rsi] ; Move a byte from source to AL
cmp al, 10
je rightCopyComplete
mov al, [rsi] ; Move a byte from source to AL
mov [rdi], al ; Move AL to destination
inc rsi ; Increment source pointer
inc rdi ; Increment destination pointer
jmp rightCopy

rightCopyComplete:
mov byte [rdi], 0 ; adds a null terminal

print:
mov rax, 1
mov rdi, 1
mov rsi, leftString
mov rdx, leftStringLength
xor r10, r10
syscall

mov rax, 1
mov rdi, 1
mov rsi, rightString
mov rdx, rightStringLength
xor r10, r10
syscall