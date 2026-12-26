#!/bin/bash
echo "============================================="
echo " EaxOS запускается в QEMU!"
echo " Для отладки, следите за логами в терминале."
echo "============================================="
qemu-system-i386 -serial stdio -cdrom eaxos.iso -device ahci,id=ahci -drive id=sata0,file=disk.img,format=raw,if=none -device ide-hd,drive=sata0,bus=ahci.0 -m 256M -vga std -audiodev alsa,id=spk0,out.frequency=11025,out.channels=1,out.format=u8 -audiodev alsa,id=snd0 -machine pc,pcspk-audiodev=spk0 -device sb16,audiodev=snd0 -netdev user,id=net0 -device rtl8139,netdev=net0