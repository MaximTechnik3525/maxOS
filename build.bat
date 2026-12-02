@echo off
chcp 65001 >nul

echo === [1/4] Компиляция исходного кода maxOS ===
nasm -f elf32 entry.asm -o entry.o
if %errorlevel% neq 0 exit /b %errorlevel%

gcc -m32 -c kernel.c -o kernel.o -std=gnu99 -ffreestanding -Wall -Wextra
if %errorlevel% neq 0 exit /b %errorlevel%

gcc -m32 -c ata.c -o ata.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
if %errorlevel% neq 0 exit /b %errorlevel%

gcc -m32 -c pci.c -o pci.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
if %errorlevel% neq 0 exit /b %errorlevel%

echo === [2/4] Линковка ядра и demo.elf ===
ld -m elf_i386 --no-warn-rwx-segments -T linker.ld entry.o kernel.o ata.o pci.o -o mykernel.bin
if %errorlevel% neq 0 exit /b %errorlevel%

gcc -m32 -c demo.c -o demo_game.o -std=gnu99 -ffreestanding -O2
if %errorlevel% neq 0 exit /b %errorlevel%

ld -m elf_i386 --no-warn-rwx-segments -T app.ld demo_game.o -o demo.elf
if %errorlevel% neq 0 exit /b %errorlevel%

echo === [3/4] Компиляция порта DOOM (doom.elf) ===
if exist doom\i_main.c del /F /Q doom\i_main.c
if exist doom\w_file_posix.c del /F /Q doom\w_file_posix.c
if exist doom\w_file_win32.c del /F /Q doom\w_file_win32.c
if exist doom\i_allegromusic.c del /F /Q doom\i_allegromusic.c
if exist doom\i_allegrosound.c del /F /Q doom\i_allegrosound.c
if exist doom\i_sdlmusic.c del /F /Q doom\i_sdlmusic.c
if exist doom\i_sdlsound.c del /F /Q doom\i_sdlsound.c

if exist doom_obj rmdir /S /Q doom_obj
mkdir doom_obj

for %%f in (doom\*.c) do (
    gcc -m32 -c "%%f" -o "doom_obj\%%~nf.o" -std=gnu99 -ffreestanding -fno-builtin -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -O2 -Idoom
    if %errorlevel% neq 0 exit /b %errorlevel%
)

for /f "delims=" %%i in ('gcc -m32 -print-libgcc-file-name') do set LIBGCC=%%i
ld -m elf_i386 --no-warn-rwx-segments -T app.ld doom_obj\*.o "%LIBGCC%" -o doom.elf
if %errorlevel% neq 0 exit /b %errorlevel%

echo === [4/4] Создание структуры и генерация загрузочного диска ===
if not exist iso\boot\grub mkdir iso\boot\grub
copy /Y mykernel.bin iso\boot\ >nul
copy /Y demo.elf iso\boot\ >nul
copy /Y doom.elf iso\boot\ >nul
copy /Y doom1.WAD iso\boot\doom1.wad >nul

(
echo font=video
echo if loadfont /boot/grub/fonts/unicode.pf2 ; then
echo     insmod vbe
echo     insmod vga
echo     insmod gfxterm
echo     insmod video_all
echo     set gfxmode=1280x720
echo     local_video
echo     terminal_output gfxterm
echo fi
echo.
echo set timeout=3
echo set default=0
echo set gfxpayload=keep
echo.
echo insmod part_msdos
echo insmod fat
echo insmod ext2
echo.
echo set gfxmode=1280x720x16
echo set gfxpayload=keep
echo.
echo menuentry "maxOS" {
echo     search --no-floppy --set=root --file /boot/mykernel.bin
echo     multiboot /boot/mykernel.bin
echo     module /boot/demo.elf
echo     module /boot/doom.elf
echo     module /boot/doom1.wad
echo     boot
echo }
) > iso\boot\grub\grub.cfg

grub-mkrescue -o maxos.iso iso
if %errorlevel% neq 0 exit /b %errorlevel%

echo =============================================
echo  Сборка завершена успешно!
echo  maxOS + DOOM запускаются в QEMU!
echo =============================================

qemu-system-i386 -hda maxos.iso -m 256M -vga std -machine pc,pcspk-audiodev=snd0 -device sb16,audiodev=snd0 -audiodev dsound,id=snd0 -netdev user,id=net0 -device rtl8139,netdev=net0