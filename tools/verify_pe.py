"""Reject unexpected PE architecture/imports or missing relocation/security flags."""
import pathlib
import struct
import subprocess
import sys

path = pathlib.Path(sys.argv[1])
data = path.read_bytes()
assert data[:2] == b"MZ"
pe = struct.unpack_from("<I", data, 0x3C)[0]
assert data[pe:pe+4] == b"PE\0\0"
machine, sections = struct.unpack_from("<HH", data, pe+4)
flags = struct.unpack_from("<H", data, pe+22)[0]
assert machine == 0x8664 and flags & 0x2000 and sections > 0
opt = pe+24
assert struct.unpack_from("<H", data, opt)[0] == 0x20B
assert struct.unpack_from("<I", data, opt+16)[0] != 0
security = struct.unpack_from("<H", data, opt+70)[0]
assert security & 0x160 == 0x160
reloc_rva, reloc_size = struct.unpack_from("<II", data, opt+112+5*8)
assert reloc_rva and reloc_size
report = subprocess.check_output(["objdump", "-p", str(path)], text=True)
imports = [line.split("DLL Name:")[1].strip() for line in report.splitlines() if "DLL Name:" in line]
assert imports == ["KERNEL32.dll"], imports
print(f"PASS: PE32+ AMD64 DLL; ASLR, DEP, high-entropy VA, relocations; only KERNEL32.dll ({len(data)} bytes)")
