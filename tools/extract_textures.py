#!/usr/bin/env python3
"""Writes textures that lie between the tables of a C file from the ROM into
assets/textures, as lists of bytes that the C file includes. The textures
themselves are not part of the repository. `make setup` runs this."""

import os

ROM = "baserom.us.z64"
OUT = "assets/textures"

# name, address in the ROM, size, bytes in each number
TEXTURES = [
    ("D_800C3540", 0xC4140, 0x400, 1),
    ("D_800C3940", 0xC4540, 0x400, 1),
    ("D_800C3D40", 0xC4940, 0x400, 1),
    ("slotMachine_SpotPicture", 0xE7E40, 0x20, 1),
    ("slotMachine_SpotPicture2", 0xE7E60, 0xB28, 4),
]


def main():
    with open(ROM, "rb") as f:
        rom = f.read()
    os.makedirs(OUT, exist_ok=True)
    for name, start, size, width in TEXTURES:
        data = rom[start:start + size]
        with open(os.path.join(OUT, name + ".inc.c"), "w") as f:
            for i in range(0, size, 16):
                row = data[i:i + 16]
                numbers = [row[j:j + width].hex().upper() for j in range(0, len(row), width)]
                f.write("    " + ", ".join("0x" + n for n in numbers) + ",\n")


if __name__ == "__main__":
    main()
