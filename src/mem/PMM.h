#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include "../misc/qemu_printf.h"

typedef struct {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
}__attribute__((packed)) multiboot_info_t;

typedef struct {
    uint32_t size;
    uint32_t base_addr_low;
    uint32_t base_addr_high;
    uint32_t length_low;
    uint32_t length_high;
    uint32_t type;
} __attribute__((packed)) multiboot_mmap_entry_t;

extern uint32_t kernel_start;
extern uint32_t kernel_end;

void mem_print_info(multiboot_info_t *info);

#endif
