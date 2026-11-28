; crt0.asm - HypeAI OS .hxer program entry.
;
; The kernel jumps here with a flat ring3 context: no argc/argv/CRT
; contract beyond a valid stack. We align the stack, call main() and
; terminate the process through channel op 1 (close) with main's value
; ignored - HypeAI processes exit by closing, there is no exit status.
BITS 64
default rel

global _start
extern main

_start:
    and rsp, -16
    xor rbp, rbp
    call main
    mov eax, 1          ; channel close
    xor edx, edx
    xor ecx, ecx
    int 0xF0
.hang:
    hlt
    jmp .hang
