section .multiboot
    align 4
    dd 0x1BADB002            ; magic number for GRUB
    dd 0x00                  ; flags
    dd - (0x1BADB002 + 0x00)

global start
extern kernel_main

start:
    cli
    mov esp, stack_top
    push ebx
    push eax
    call kernel_main
    hlt

section .kernel_stack nobits alloc noexec write
align 16
stack_bottom:
    resb 0x4000
stack_top:

