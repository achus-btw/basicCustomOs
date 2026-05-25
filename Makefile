OBJECTS = loader.o kmain.o io/io.o  serial/inb.o
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
  			 -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c -O3

LDFLAGS = -T link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf
all: kernel.elf
kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf
os.iso: kernel.elf
	@cp kernel.elf iso/boot/kernel.elf
	@genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso && echo "run make fix to fix kvm issues"
run: os.iso
	@qemu-system-x86_64 \
		-cdrom os.iso \
		-m 512M \
		-boot d \
		-serial stdio \
		-enable-kvm
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@
%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@
%.o: %.h
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -rf *.o kernel.elf os.iso@
fix:
	sudo modprobe kvm_amd
