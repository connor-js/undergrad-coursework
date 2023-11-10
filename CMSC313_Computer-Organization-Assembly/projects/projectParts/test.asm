section .data

prompttext:   db "Please enter the text", 10, 0
promptacttext equ $-prompttext

promptnum:    db "Enter a number between 2 and the total number of characters in the string", 10, 0
promptactnum  equ $-promptnum

section .bss
revString resb 128
revNum resb 2

stringLen resb 2

leftString resb 99
leftStringLen resb 2

rightString resb 99
rightStringLen resb 2

tempString resb 99

loopInc resb 2

counting resb 2


section .text

global main

main:

mov rax, 1
mov rdi, 1
mov rsi, prompttext
mov rdx, promptacttext
syscall

mov rax, 0
mov rdi, 0
mov rsi, revString
mov rdx, 128
syscall

mov byte [rsi + rax], 0 ; Add null terminator after the string

mov rax, 1
mov rdi, 1
mov rsi, promptnum
mov rdx, promptactnum
syscall

mov rax, 0
mov rdi, 0
mov rsi, revNum
mov rdx, 2
syscall

mov al, [revNum] ; Load in rev num to rax
sub al, 48 ; converts to integer by subtracting 48
mov [revNum], al ; stores the corrected rev num

execute:
mov rsi, revString ; makes it so rsi points to rev string
xor r10, r10 ; clears r10 just in case

nextChar:
mov al, [rsi] ; loads first charchter of rev string in to al
cmp al, 0 ; checks this is not end of string
je checkers ; jumps to check if it is

inc rsi ; points rsi to next charcter in rev string
inc r10 ; increments count for number or charcter
jmp nextChar ; repeats process

checkers:
mov r11, [revNum] ; points r11 to number being reversed from
cmp r10, r11 ; compares to make sure this number not >= num of characters
jge main ; jumps to main restarting if so
mov [stringLen], r10 ; else it stores the value in string length and continues

xor rax, rax ; Clear rax register
mov al, [revNum] ; Load the number entered by the user into the lower byte of rax
mov [leftStringLen], al ; Store the left string length (since it's the same as revNum)
sub r10, rax ; Subtract the left string length from total length to get right string length
mov [rightStringLen], r10 ; Store the right string length

stringStore:
xor r11, r11 ; Resets the registers being used
xor r10, r10
xor rax, rax
xor rsi, rsi
xor rdi, rdi

mov rsi, revString ; Points rsi to start of revString
mov rdi, leftString ; points rdi to start of left string
mov r11b, [revNum] ; Sets r11 to number of characters in that will be reversed

leftHalf:
mov al, [rsi] ; moves charcter into rax
mov [rdi], al ; moves chracter into left string
inc r10 ; incremented count so know what character on
cmp r10, r11 ; checks if at split point for the reversing
je addNullLeftString ; jumps to create right half of string if so

inc rsi ; increments values then repeats
inc rdi
jmp leftHalf

addNullLeftString:
mov byte [rdi], 0 ; Adds null terminator to end of leftString
jmp rightHalf ; jump to rightHalf

rightHalf:
mov rdi, rightString ; sets up to create tight string by changing rdi
inc rsi ; increments so it starts with next character

startRightHalf:
mov al, [rsi] ; moves character into al
mov [rdi], al ; moves al character into right hand side

cmp al, 0 ; checks if at end of string and begins reversing if so
je addNullRightString

inc rsi ; Increments then begins loop again
inc rdi
jmp startRightHalf

addNullRightString:
mov byte [rdi], 0 ; Adds null terminator to end of right string


reverseLString:
mov rsi, leftString
xor rax, rax
mov al, [leftStringLen]
mov rdi, leftString
add rdi, rax
dec rdi ; makes its last valid character in string

loop_reverseL:
cmp rsi, rdi
jge reverseRString

mov al, [rsi]
mov bl, [rdi]
mov [rsi], bl
mov [rdi], al

inc rsi
dec rdi
jmp loop_reverseL

reverseRString:
mov rsi, rightString
xor rax, rax
mov al, [leftStringLen]
mov rdi, rightString
add rdi, rax
dec rdi; goes back so starts at last valid character

loop_reverseR:
cmp rsi, rdi
jge print

mov al, [rsi]
mov bl, [rdi]
mov [rsi], bl
mov [rdi], al

inc rsi
dec rdi
jmp loop_reverseR

print:
mov rax, 1
mov rdi, 1
mov rsi, leftString
mov rdx, leftStringLen
xor r10, r10
syscall

mov rax, 1
mov rdi, 1
mov rsi, rightString
mov rdx, rightStringLen
xor r10, r10
syscall