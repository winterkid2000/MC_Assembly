/* Handwritten x86-64 assembly, Intel syntax, GNU assembler.
   Transport control: generate history, sample flight, compare boundary,
   advance to collision or score leakage; RNG is xorshift64*. */
.intel_syntax noprefix
.text
.globl mc_run
.globl mc_uniform
mc_run:
    push rbx
#ifdef _WIN32
    sub rsp, 32
    mov rbx, rcx
#else
    mov rbx, rdi
#endif
    test rbx, rbx
    jz .Ldone
.Lhistory:
    call source_start
    test eax, eax
    jz .Lnext
.Ltransport:
    call sample_distances
    /* C helper returns 1 if the sampled flight reaches the boundary. */
    test eax, eax
    jnz .Lboundary
    call collide
    test eax, eax
    jnz .Ltransport
    jmp .Lnext
.Lboundary:
    call score_exit
.Lnext:
    call finish_history
    dec rbx
    jnz .Lhistory
.Ldone:
#ifdef _WIN32
    add rsp, 32
#endif
    pop rbx
    ret

/* double mc_uniform(uint64_t *state), strict open interval (0,1). */
mc_uniform:
#ifdef _WIN32
    mov r8, rcx
#else
    mov r8, rdi
#endif
    mov rax, [r8]
    mov rdx, rax
    shr rdx, 12
    xor rax, rdx
    mov rdx, rax
    shl rdx, 25
    xor rax, rdx
    mov rdx, rax
    shr rdx, 27
    xor rax, rdx
    mov [r8], rax
    mov rdx, 2685821657736338717
    imul rax, rdx
    shr rax, 12
    cvtsi2sd xmm0, rax
    mov rax, 0x3fe0000000000000
    movq xmm1, rax
    addsd xmm0, xmm1
    mov rax, 0x3cb0000000000000
    movq xmm1, rax
    mulsd xmm0, xmm1
    ret
#ifndef _WIN32
.section .note.GNU-stack,"",@progbits
#endif
