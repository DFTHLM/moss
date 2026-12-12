#include "PMM.h"

uint32_t mem_end(uint32_t start, uint32_t length){
    uint32_t current = start;
    uint32_t end =  (start + length);
    
    uint32_t last_byte = 0;

    while (current < end){
        uint32_t current_end = 0;
        multiboot_mmap_entry_t *entry = (multiboot_mmap_entry_t *)current;

        if (entry->type == 1 && entry->base_addr_high == 0){
            if (entry->length_high > 0){
                return 0xFFFFF000;
            }

            if (entry->length_low > 0xFFFFF000 - entry->base_addr_low) {
                return 0xFFFFF000;
            }
            
            current_end = entry->base_addr_low + entry->length_low;

            if (current_end > last_byte) {
                last_byte = current_end;
            }
        }

        current = current + entry->size + sizeof(entry->size);
    }

    return last_byte;

}

int reserve_range(uint32_t address_start, uint32_t address_end){
    uint32_t bitmap_start = kernel_end + 4;
}

void mem_print_info(multiboot_info_t *info){
    dprintf("Flags %b\n", info->flags);
    dprintf("memmap length: %u\n", info->mmap_length);
    dprintf("memmap address: 0x%x\n", info->mmap_addr);

    dprintf("Kernel start: 0x%x, kernel end: 0x%x\n", &kernel_start, &kernel_end);

    uint32_t last_byte = mem_end(info->mmap_addr, info->mmap_length);
    dprintf("Memory end 0x%x\n", last_byte);
    int bitmap_length_bits = last_byte / 4096;
    dprintf("Overall pages in memory: %u\n", bitmap_length_bits);
    int bitmap_length_pages = (((bitmap_length_bits + 7) / 8) + 4095) / 4096;
    dprintf("Bitmap length (pages): %u\n", bitmap_length_pages);
}

