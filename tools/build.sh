#!/bin/bash
set -e
cd "$(dirname "$0")/.."

ARCH=$(uname -m)
if [ "$ARCH" = "aarch64" ] || [ "$ARCH" = "arm64" ]; then
    if command -v i686-elf-gcc >/dev/null 2>&1; then
        CC="i686-elf-gcc"
        LD="i686-elf-ld"
    elif command -v i686-linux-gnu-gcc >/dev/null 2>&1; then
        CC="i686-linux-gnu-gcc"
        LD="i686-linux-gnu-ld"
    else
        echo "Ошибка: не найден кросс-компилятор (установи gcc-i686-linux-gnu и binutils-i686-linux-gnu)"
        exit 1
    fi
    CFLAGS_ARCH="-fno-pie -fno-stack-protector -Wno-error=implicit-function-declaration"
else
    CC="gcc"
    LD="ld"
    CFLAGS_ARCH="-m32 -fno-pie -fno-stack-protector"
fi

mkdir -p out

echo "=== [1/4] Компиляция исходного кода maxOS ==="
nasm -f elf32 entry.asm -o out/entry.o
$CC $CFLAGS_ARCH -c kernel.c -o out/kernel.o -std=gnu99 -ffreestanding -Wall -Wextra
$CC $CFLAGS_ARCH -c ata.c -o out/ata.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
$CC $CFLAGS_ARCH -c pci.c -o out/pci.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra

echo "=== [2/4] Линковка ядра, demo.elf и game.elf ==="
$LD -m elf_i386 --no-warn-rwx-segments -T linker.ld out/entry.o out/kernel.o out/ata.o out/pci.o -o out/mykernel.bin

$CC $CFLAGS_ARCH -c demo.c -o out/demo_game.o -std=gnu99 -ffreestanding -O2
$LD -m elf_i386 --no-warn-rwx-segments -T app.ld out/demo_game.o -o out/demo.elf

echo "=== [3/4] Компиляция порта DOOM (doom.elf) ==="
rm -f doom/i_main.c doom/w_file_posix.c doom/w_file_win32.c doom/i_allegromusic.c doom/i_allegrosound.c doom/i_sdlmusic.c doom/i_sdlsound.c
rm -rf out/doom_obj
mkdir -p out/doom_obj
for f in doom/*.c; do
    base=$(basename "$f" .c)
    $CC $CFLAGS_ARCH -c "$f" -o "out/doom_obj/${base}.o" -std=gnu99 -ffreestanding -Wno-error=incompatible-pointer-types -Wno-error=implicit-function-declaration -Wno-error=int-conversion -fno-builtin -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -O2 -Idoom
done
LIBGCC=$($CC $CFLAGS_ARCH -print-libgcc-file-name)
$LD -m elf_i386 --no-warn-rwx-segments -T app.ld out/doom_obj/*.o "$LIBGCC" -o out/doom.elf

echo "=== [4/4] Создание структуры и генерация загрузочного диска ==="
rm -rf out/iso
mkdir -p out/iso/boot/grub

cp out/mykernel.bin out/iso/boot/
cp out/demo.elf out/iso/boot/
cp out/doom.elf out/iso/boot/
cp doom1.WAD out/iso/boot/doom1.wad

cat << 'EOF' > out/iso/boot/grub/grub.cfg
font=video
if loadfont /boot/grub/fonts/unicode.pf2 ; then
    insmod vbe
    insmod vga
    insmod gfxterm
    insmod video_all
    set gfxmode=1280x720
    local_video
    terminal_output gfxterm
fi

set timeout=3
set default=0
set gfxpayload=keep

insmod part_msdos
insmod fat
insmod ext2

set gfxmode=1280x720x16
set gfxpayload=keep

menuentry "maxOS" {
    search --no-floppy --set=root --file /boot/mykernel.bin
    multiboot /boot/mykernel.bin
    module /boot/demo.elf
    module /boot/doom.elf
    module /boot/doom1.wad
    module /boot/game.elf
    boot
}
EOF

grub-mkrescue -o out/maxos.iso out/iso

echo "============================================="
echo " Сборка завершена успешно!"
echo " maxOS + DOOM + game.elf запускаются в QEMU!"
echo "============================================="

qemu-system-i386 -hda out/maxos.iso -m 256M -vga std -machine pc,acpi=off,pcspk-audiodev=snd0 -device sb16,audiodev=snd0 -audiodev alsa,id=snd0 -netdev user,id=net0 -device rtl8139,netdev=net0

