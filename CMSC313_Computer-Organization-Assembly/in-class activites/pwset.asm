
section .data

promptpw:		db	"Set password, must be 5 characters", 10, 0
promptlen	equ	$-promptpw

promptu:	db	"Set username must be 8 characters", 10, 0
promptulen	equ	$-promptu


promptb		db	"Username ", 10, 0
promptblen	equ	$-promptb

prompto		db	"Password ", 10, 0
promptolen	equ	$-prompto

nomoretries	db	"You have run out of attempts, goodbye", 10, 0
nmtlen		equ	$-nomoretries

invalidprompt	db	"Invalid username or password",10,0
invalidplen	equ	$-invalidprompt

promptSuccess	db	"Success! Goodbye", 10, 0
successplen	equ	$-promptSuccess

section .bss

setUsername	resb	9
userUsername	resb 	9
setPassword	resb 	6
userPassword	resb	6



section .text

global main

main:

mov rax, 1
mov rdi, 1
mov rsi, promptu
mov rdx, promptulen
syscall


mov rax, 0
mov rdi, 0
mov rsi, setUsername
mov rdx, 256
syscall

mov rax, 1
mov rdi, 1
mov rsi, promptpw
mov rdx, promptlen
syscall

mov rax, 0
mov rdi, 0
mov rsi, setPassword
mov rdx, 256
syscall


pwprocessing:
xor r15 ,r15

attemptcnt:
inc r15
cmp r15,4
je outoftries

mov rax, 1
mov rdi, 1
mov rsi, promptb
mov rdx, promptblen
syscall


mov rax, 0
mov rdi, 0
mov rsi, userUsername
mov rdx, 256
syscall

mov rax, 1
mov rdi, 1
mov rsi, prompto
mov rdx, promptolen
syscall

mov rax, 0
mov rdi, 0
mov rsi, userPassword
mov rdx, 256
syscall




mov r9, setUsername
mov r10, userUsername
mov r12, 7
add r12, r9
xor r11, r11
xor rax, rax

checkuser:
mov al, [r9]
cmp al, [r10]
jne invalid
cmp r9, r12
je checkpwinit
inc r9
inc r10
jmp checkuser

checkpwinit:
mov r9, setPassword
mov r10, userPassword
xor r11, r11
xor rax, rax

checkpw:
mov al, [r9]
cmp al, [r10]
jne invalid
cmp al, 10
je success
inc r9
inc r10
jmp checkpw



success:
mov rax, 1
mov rdi, 1
mov rsi, promptSuccess
mov rdx, successplen
syscall
jmp endProgram


 
invalid:
mov rax, 1
mov rdi, 1
mov rsi,invalidprompt
mov rdx,invalidplen
syscall

jmp attemptcnt


outoftries:
mov rax, 1
mov rdi, 1
mov rsi, nomoretries
mov rdx, nmtlen
syscall


endProgram:
mov rax, 60
xor rdi,rdi
syscall
