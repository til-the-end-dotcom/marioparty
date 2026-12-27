"""Changes __LeoBootGame2 in the ROM the way libleo does.

LeoBootGame (src/83490.c) subtracts a key from the third byte of every word of this function and adds it to the
fourth byte before it calls it, so the ROM has to contain the opposite. The key is the byte sum of the address.
__LeoBootGame3 is still assembly taken from the ROM, so it already has these values.
"""
import sys

ADDRESS, OFFSET, SIZE = 0x800829CC, 0x835CC, 0x344

key = sum(ADDRESS.to_bytes(4, "big")) & 0xFF
with open(sys.argv[1], "r+b") as rom:
    rom.seek(OFFSET)
    code = bytearray(rom.read(SIZE))
    for i in range(0, SIZE, 4):
        code[i + 2] = (code[i + 2] + key) & 0xFF
        code[i + 3] = (code[i + 3] - key) & 0xFF
    rom.seek(OFFSET)
    rom.write(code)
