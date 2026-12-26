# Building AJR

## Requirements

- Linux x86-64 (tested on Debian with GCC 14.2 and GNU binutils 2.44).
- GNU Make, GCC, GNU ld with the i386pep emulation, objdump, Python 3 and Bash.
- No game files or proprietary SDK are required for the simulated tests.

On Debian 13:

```sh
sudo apt-get install gcc binutils make python3
make test
```

The output is `dist/AutoJacketRestore.dll`. The build uses the same freestanding C and Windows x64 calling convention approach as 0.5.2. A temporary import stub generates the KERNEL32 import library and is never part of the release. The generated DLL imports only the system KERNEL32 library.

Run `make clean && make test` to rebuild from scratch. The timestamp is fixed for reproducible linking. Use `sha256sum dist/AutoJacketRestore.dll` to verify the binary against the release checksum.

The simulated loader maps the produced PE image, applies relocations, resolves mock Win32 imports and executes the real DLL instructions against synthetic game memory. It does not launch a Windows game or either VODKA loader.

The GNU ELF-to-PE build does not emit Windows x64 unwind tables. The release preserves the existing build approach; see VALIDATION.md for the scope of live testing. A future native Windows-target compiler build with unwind metadata is recommended before broader deployment.
