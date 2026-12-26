# Building AJR

## Requirements

- Linux x86-64 (tested on Debian 13).
- GCC, GNU binutils, GNU Make, Python 3 and Bash.
- No proprietary SDK or game files required.

## Build and test

On Debian 13, from the repository root:

```sh
sudo apt-get update
sudo apt-get install gcc libc6-dev binutils make python3
make test
```

The Windows x64 DLL is generated at `dist/AutoJacketRestore.dll`.

For a clean rebuild:

```sh
make clean && make test
```

To verify the binary against the release checksum:

```sh
sha256sum dist/AutoJacketRestore.dll
```

See [validation](VALIDATION.md) for test coverage and limitations.
