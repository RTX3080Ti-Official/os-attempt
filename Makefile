C_SOURCES = $(wildcard kernel/*.c drivers/*.c cpu/*.c)
HEADERS = $(wildcard kernel/*.h drivers/*.h cpu/*.h)
OBJ = build/kernel_entry.o build/interrupt.o ${C_SOURCES:.c=.o}
# Convert sources to build/ folder paths
OBJ_IN_BUILD = $(subst kernel/,build/,$(subst drivers/,build/,$(subst cpu/,build/,$(OBJ))))

all: build/os-image.bin

build/os-image.bin: build/boot.bin build/kernel.bin
	cat $^ > $@
	truncate -s 10240 $@

build/kernel.bin: build/kernel_entry.o build/interrupt.o build/main.o build/idt.o build/keyboard.o build/screen.o build/util.o build/vga.o
	ld -m elf_i386 -o $@ -T linker.ld $^ --oformat binary

build/screen.o: drivers/screen.c
	gcc -m32 -ffreestanding -fno-pic -fno-stack-protector -c $< -o $@

build/vga.o: drivers/vga.c
	gcc -m32 -ffreestanding -fno-pic -fno-stack-protector -c $< -o $@

build/%.o: kernel/%.c
	gcc -m32 -ffreestanding -fno-pic -fno-stack-protector -c $< -o $@

build/%.o: drivers/%.c
	gcc -m32 -ffreestanding -fno-pic -fno-stack-protector -c $< -o $@

build/%.o: cpu/%.c
	gcc -m32 -ffreestanding -fno-pic -fno-stack-protector -c $< -o $@

build/%.o: asm/%.asm
	nasm $< -f elf -o $@

build/boot.bin: asm/boot.asm
	nasm $< -f bin -o $@

clean:
	rm -rf build/*