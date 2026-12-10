CC = gcc
LD = ld
AS = nasm

CFLAGS = -m32 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -mno-sse -mno-sse2 -mno-mmx -mno-80387 -Wall -Wextra -g
LDFLAGS = -m elf_i386 -T link.ld

BUILD_DIR = build
SRC_ROOT = src
SRC_DIRS = $(addprefix $(SRC_ROOT)/, cpu drivers kernel misc prog mem)

SRC_C = $(wildcard $(addsuffix /*.c, $(SRC_DIRS)))
SRC_ASM = $(wildcard $(addsuffix /*.asm, $(SRC_DIRS)))

OBJ = $(patsubst $(SRC_ROOT)/%.c, $(BUILD_DIR)/%.o, $(SRC_C)) \
      $(patsubst $(SRC_ROOT)/%.asm, $(BUILD_DIR)/%.o, $(SRC_ASM))

all: moss

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_ROOT)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_ROOT)/%.asm
	mkdir -p $(dir $@)
	$(AS) -f elf32 $< -o $@

moss: $(OBJ)
	$(LD) $(LDFLAGS) -o $@ $(OBJ)

run: moss
	cp moss iso/boot/moss
	grub-mkrescue iso -o moss.iso
	qemu-system-x86_64 -cdrom moss.iso -m 512 -d int -debugcon stdio

clean:
	rm -rf $(BUILD_DIR)

diag:
	python3 ./diagrams/generate.py
