# YassoOS

**My own operating system, written from scratch in C and assembly.**

YassoOS is its own kernel: it doesn't use any Windows, macOS or Linux code. It prints a hello message straight to the screen, and you can type on it with a keyboard driver I wrote myself.

```
Hello from my own OS!
Type something:
hi youtube, this is yassoos
```

Made by Yasin. Watch the video on my YouTube channel, **Level Up Projects**.

---

## Try it (no coding needed)

### Option 1: Mac or Linux, one command

1. Install QEMU (a free virtual machine) once:
   - Mac: `brew install qemu` (needs [Homebrew](https://brew.sh))
   - Linux: `sudo apt install qemu-system-x86`
2. Download this project (green **Code** button, then **Download ZIP**) and unzip it.
3. Open Terminal in the folder and run:

```
sh run.sh
```

That's the same as `qemu-system-i386 -kernel yassoos.bin`.

### Option 2: Windows

1. Install QEMU from [qemu.org/download](https://www.qemu.org/download/#windows).
2. Download this project and unzip it.
3. Double-click **run.bat**.

### Option 3: as a normal virtual machine (UTM or VirtualBox)

Download **YassoOS.iso**, a bootable disk, from the [Releases page](https://github.com/Yassin-Mohammed6/YassoOS/releases/latest).

- **UTM (Mac):** Create a New VM, choose **Emulate**, then **Other**, pick `YassoOS.iso` as the boot image, set the architecture to **x86_64 / i386**, and start it.
- **VirtualBox:** New VM, type **Other**, version **Other/Unknown**, no hard disk, then put `YassoOS.iso` in the CD drive and start it.

Click inside the window and start typing.

---

## How it works

| File | What it does |
| --- | --- |
| `boot.s` | Assembly. Marks the file as bootable (Multiboot header), sets up a stack, then jumps into the kernel. |
| `kernel.c` | The kernel in C. Clears the screen, writes text straight into video memory (`0xB8000`), and reads the keyboard from port `0x60`. |
| `linker.ld` | Tells the linker to load the kernel at 1 MB in memory. |
| `Makefile` | Builds everything. |

## Build it yourself

You need a 32-bit x86 compiler.

- Linux: `sudo apt install build-essential gcc-multilib grub-pc-bin xorriso`, then `make` (and `make iso` for the disk).
- Mac: `brew install i686-elf-gcc i686-elf-binutils`, then `make CC=i686-elf-gcc AS=i686-elf-as LD=i686-elf-ld`.

## What's next

- Shift and capital letters
- Scrolling text
- Simple commands like `help` and `clear`
- Booting on a real computer
