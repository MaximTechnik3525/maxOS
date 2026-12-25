@echo off
chcp 65001 >nul

echo =============================================
echo  maxOS запускается в QEMU!
echo =============================================

qemu-system-i386 -serial stdio -hda maxos.iso -m 256M -vga std -machine pc,pcspk-audiodev=snd0 -device sb16,audiodev=snd0 -audiodev alsa,id=snd0 -netdev user,id=net0 -device rtl8139,netdev=net0
pause