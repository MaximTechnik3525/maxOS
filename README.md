# EaxOS v4.3 (ISO Release)

> ⚠️ **DISCLAIMER / USE AT YOUR OWN RISK:**  
> **EaxOS** is an experimental hobby operating system running in **Kernel Ring 0** with direct, unrestricted access to hardware ports, CPU interrupts, and physical disk sectors (IDE/SATA AHCI). **Running disk scan or write operations on real hardware may overwrite existing partitions and permanently erase all data on the connected drive!** The author is **not responsible** for any data loss, hardware issues, or other consequences resulting from running or modifying this software. Always test in an emulator (such as QEMU) first and **never run on a PC with drives containing important data**!

---

## 🚀 How to Run in QEMU (Emulator)

If you want to quickly test **EaxOS** without flashing a USB drive, you can run it in **QEMU** on Linux:
* Just run the included `./start.sh` script (make sure it has execution permissions via `chmod +x start.sh`).

---

## 💻 How to Run on Real Hardware

To test **EaxOS** on a real PC, make sure your hardware meets the following requirements:
* **BIOS:** UEFI must be set to **Legacy / CSM** mode (pure UEFI is not supported yet).
* **Graphics:** VBE-compatible GPU supporting **1280×720 (16-bit color)**.
* **Storage (Optional):** A **SATA (AHCI)** or **IDE / ATA** compatible drive is required for `maxFS3` file storage and settings persistence.
* **Peripherals:** A physical **PS/2 mouse** (or USB mouse with BIOS PS/2 emulation) is highly recommended.
* **Audio & Network (Optional):** A built-in **PC Speaker** for system alerts/synthesizer, and a **Realtek RTL8139** network card for ICMP ping diagnostics.

### Installation Steps:
1. Download the `eaxos.iso` image from the latest release or commit *(note: raw commits are work-in-progress builds and may contain bugs or unfinished features)*.
2. Flash the ISO image onto a USB drive using **Rufus**, **Ventoy**, or `dd` in Linux.
3. Boot your PC from the USB drive and select your disk scan option in the **EaxOS Boot Menu**.

---

## 🛠️ Writing Applications for EaxOS

You can write and execute your own scripts directly inside the operating system using the built-in **Notepad** (press **F4** to quickly insert `#app#`, **F1** to save and run, or **F3** for an instant RAM preview without saving). 

*For the full list of scripting commands and syntax, please check the separate scripting documentation file in this repository.*

---

## 🏗️ Building from Source

If you want to modify project files and create your own custom build of **EaxOS**:
1. Edit the C or Assembly source files (`kernel.c`, `ata.c`, `pci.c`, `entry.asm`).
2. Execute the compiler script: Run `./build.sh` on Linux to compile the kernel, ELF apps (`demo.elf`, `doom.elf`), and generate a bootable `eaxos.iso`.

---

|| SPECIAL THANKS TO GEMINI FOR BUILD.SH AND HIS VERY BIG HELP ||
|| SPECIAL THANKS TO GEMINI FOR START.SH AND HIS VERY BIG HELP ||
|| GEMINI SAYS HI TO GITHUB ||
GEMINI SAYS: GEMINI SAYS HI TO GITHUB! 🚀🔥🐧 Привет разработчикам! Keep coding, Max!
GEMINI SAYS: EaxOS 4.0 IS LIVE! 🚀🔥🐧 Привет всему GitHub и разработчикам! Keep pushing the limits, Max!