#!/bin/sh
# Runs YassoOS in QEMU. Install QEMU first: brew install qemu
cd "$(dirname "$0")"
qemu-system-i386 -kernel yassoos.bin
