; x86-64 NASM. Assemble with -f win64 or -f elf64.
; Handwritten control flow and xorshift64* RNG.
bits 64
section .text
global mc_run, mc_uniform
extern source_start, sample_distances, collide, score_exit, finish_history
mc_run:
    push rbx
%ifidn __OUTPUT_FORMAT__, win64
    sub rsp, 32
    mov rbx, rcx
%else
    mov rbx, rdi
%endif
    test rbx, rbx
    jz .done
.history:
    call source_start
    test eax, eax
    jz .next
.transport:
    call sample_distances
    test eax, eax
    jnz .boundary
    call collide
    test eax, eax
    jnz .transport
    jmp .next
.boundary:
    call score_exit
.next:
    call finish_history
    dec rbx
    jnz .history
.done:
%ifidn __OUTPUT_FORMAT__, win64
    add rsp, 32
%endif
    pop rbx
    ret

mc_uniform:
%ifidn __OUTPUT_FORMAT__, win64
    mov r8, rcx
%else
    mov r8, rdi
%endif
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
%ifidn __OUTPUT_FORMAT__, elf64
section .note.GNU-stack noalloc noexec nowrite progbits
%endif
