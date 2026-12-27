@echo off
REM Runs YassoOS in QEMU. Install QEMU first from qemu.org/download
cd /d "%~dp0"
if exist "C:\Program Files\qemu\qemu-system-i386.exe" (
  "C:\Program Files\qemu\qemu-system-i386.exe" -kernel yassoos.bin
) else (
  qemu-system-i386 -kernel yassoos.bin
)
