# Assembly glue between macOS (System V) code and the loader.
    .intel_syntax noprefix
    .text

# Reached from an unresolved-import thunk with r11 = import index.
    .globl missing_common
missing_common:
    push rdi
    push rsi
    push rdx
    push rcx
    push r8
    push r9
    sub rsp, 8
    mov rdi, r11
    lea rsi, [rsp + 8]
    call report_missing_import
    add rsp, 8
    pop r9
    pop r8
    pop rcx
    pop rdx
    pop rsi
    pop rdi
    ret

# void enter_mac(uint64_t regs[8], uint64_t *host_rsp)   (Windows ABI)
# regs: rip rsp rdi rsi rdx rcx r8 r9. Saves the Windows stack pointer for thread exit.
    .globl enter_mac
enter_mac:
    mov [rdx], rsp
    mov rax, rcx
    mov r11, [rax]
    mov rdi, [rax + 16]
    mov rsi, [rax + 24]
    mov rdx, [rax + 32]
    mov rcx, [rax + 40]
    mov r8,  [rax + 48]
    mov r9,  [rax + 56]
    mov rsp, [rax + 8]
    xor ebp, ebp
    xor ebx, ebx
    jmp r11
