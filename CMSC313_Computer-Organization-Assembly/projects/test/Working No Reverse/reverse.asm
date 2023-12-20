section .data

prompttext:   db "Please enter the text", 10, 0
promptacttext equ $-prompttext

promptnum:    db "Enter a number between 2 and the total number of characters in the string", 10, 0
promptactnum  equ $-promptnum

revanswer:    db "Unedited String", 10, 0
noedit        equ $-revanswer

editanswer:   db "Edited String", 10, 0
yesedit       equ $-editanswer

section .bss

enteredString resb 99
enteredStringLength resb 1
enteredReversePoint resb 1
reversePointInt resb 1
reversedString resb 99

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
mov rsi, enteredString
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
mov rsi, enteredString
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
mov rsi, enteredString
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

exit:
mov rax, 60
xor rdi, rdi
syscall