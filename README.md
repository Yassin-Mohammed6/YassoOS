# Yasso OS 2.0 "Nile"

**My own operating system, written from scratch in C and assembly.**

Yasso OS boots on its own, with its own logo, kernel and window system. It is not an app inside Windows or macOS. It has a glass desktop with widgets, a menu bar, a Dock that grows under your mouse, a Launcher, a lock screen, a screensaver and a setup assistant that creates your account.

Made by Yasin. Watch the video on my YouTube channel, **Level Up Projects**.

## Apps

| | |
| --- | --- |
| **Work** | Write, Sheets (formulas and charts), Slides (themes, full-screen Play), Notes, Reminders, Calendar |
| **Connect** | Web (built-in pages), Mail, Messages (with the Yasso Assistant), Phone |
| **Create** | Photos, Paint |
| **Play** | Chess against Yasso AI (Easy, Medium, Hard), 2048 |
| **Utilities** | Files, Locate, Terminal, Calculator, Clock, Settings, App Center |

Clock and 2048 install from the App Center.

## Download

Get **YassoOS-2.0.iso** from the [Releases page](https://github.com/Yassin-Mohammed6/YassoOS/releases/latest).

## Run it in a virtual machine

### Mac (QEMU)

1. Install QEMU once: `brew install qemu` (needs [Homebrew](https://brew.sh)).
2. Put `YassoOS-2.0.iso` in your Downloads folder, open Terminal and paste:

```
cd ~/Downloads
qemu-img create -f raw yasso-disk.img 64M
qemu-system-i386 -cdrom YassoOS-2.0.iso -drive file=yasso-disk.img,format=raw,if=ide -m 256 -vga std -rtc base=localtime
```

Create the disk only once (it keeps your account and files). After that, run just the last line.
Click inside the window to use the mouse. On Macs with Apple chips it runs a little slower, because QEMU imitates a PC.

### UTM (Mac)

New VM, choose **Emulate**, then **Other**, pick `YassoOS-2.0.iso`, give it 256 MB of memory and a small IDE drive.

### Windows

**VirtualBox:** new VM, Type **Other**, Version **Other/Unknown**, 256 MB of memory and a small IDE hard disk. Put the ISO in the optical drive. Under System, set the pointing device to **PS/2 Mouse**.

## Using it

- **F4** opens the Launcher. **Ctrl+Space** searches apps and files.
- The logo menu (top left) has Settings, Lock Screen, Restart and Shut Down.
- In Terminal, type `help`. Try `neofetch`.

## About the code in this folder

The source files here (`boot.s`, `kernel.c`) are my **first tiny kernel**, where YassoOS started: it prints a hello message and lets you type. The full Yasso OS 2.0 source code is coming soon.
