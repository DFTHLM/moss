; irq_stubs.asm

%macro IRQ 2                ; %1 = IRQ number, %2 = vector
global irq%1
irq%1:
    push dword 0            ; dummy error code, keeps struct regs identical
    push dword %2           ; vector number
    jmp irq_common
%endmacro

IRQ 0,  32
IRQ 1,  33
IRQ 2,  34
IRQ 3,  35
IRQ 4,  36
IRQ 5,  37
IRQ 6,  38
IRQ 7,  39
IRQ 8,  40
IRQ 9,  41
IRQ 10, 42
IRQ 11, 43
IRQ 12, 44
IRQ 13, 45
IRQ 14, 46
IRQ 15, 47

extern irq_handler

irq_common:
    pusha
    push ds
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    cld
    push esp                ; pointer to struct regs
    call irq_handler
    add esp, 4

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    popa
    add esp, 8              ; drop vector + dummy error code
    iret

global irq_stub_table
irq_stub_table:
%assign i 0
%rep 16
    dd irq %+ i
%assign i i+1
%endrep
