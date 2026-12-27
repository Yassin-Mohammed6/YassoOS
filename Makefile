# Build YassoOS. Needs a 32-bit x86 GCC (Linux: gcc with -m32, Mac: brew install i686-elf-gcc)
CC ?= gcc
AS ?= as
LD ?= ld
CFLAGS = -m32 -ffreestanding -O2 -fno-pie -fno-stack-protector -Wall -Wextra

all: yassoos.bin

boot.o: boot.s
	$(AS) --32 boot.s -o boot.o

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

yassoos.bin: boot.o kernel.o linker.ld
	$(LD) -m elf_i386 -T linker.ld -o yassoos.bin boot.o kernel.o

iso: yassoos.bin
	mkdir -p iso/boot/grub
	cp yassoos.bin iso/boot/yassoos.bin
	printf 'set timeout=0\nset default=0\nmenuentry "YassoOS" {\n  multiboot /boot/yassoos.bin\n  boot\n}\n' > iso/boot/grub/grub.cfg
	grub-mkrescue -o YassoOS.iso iso

run: yassoos.bin
	qemu-system-i386 -kernel yassoos.bin

clean:
	rm -rf *.o yassoos.bin iso YassoOS.iso
