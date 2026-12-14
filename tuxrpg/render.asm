section .bss
    buf resb 64
    input resb 32

section .data
    msg1 db "Teste de Output", 10
    tmn1 equ $ - msg1
    msg2 db "Renderizador TuxRPG", 10
    tmn2 equ $ - msg2
    prompt1 db "Digite algo: "
    tmn3 equ $ - prompt1

section .text
    global _start

copiar:
    mov rcx, rdx
    rep movsb
    ret

sys_write:
    mov rax, 1
    mov rdi, 1
    syscall
    ret

sys_input:
    mov rax, 0
    mov rdi, 0
    syscall
    ret

testes:
    mov rsi, msg2
    mov rdi, buf
    mov rdx, tmn2
    call copiar


    mov rsi, buf
    mov rdx, tmn2
    call sys_write

    mov rsi, msg1
    mov rdi, buf
    mov rdx, tmn1
    call copiar
    
    mov rsi, buf
    mov rdx, tmn1
    call sys_write

    mov rsi, prompt1
    mov rdi, buf
    mov rdx, tmn3
    call copiar

    mov rsi, buf
    mov rdx, tmn3
    call sys_write

    mov rsi, buf
    mov rdx, 32
    call sys_input

    mov rdx, rax
    mov rsi, buf
    call sys_write
    ret

_start:
    cld
    call testes
    mov rax, 60
    xor rdi, rdi
    syscall