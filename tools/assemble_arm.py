#!/usr/bin/env python3
"""Assemble ARMv5TE source and adapt modern ARM branch relocations for the legacy MW linker.

Clang emits R_ARM_CALL/R_ARM_JUMP24 for external ARM B/BL. CodeWarrior's
pre-EABI linker accepts R_ARM_PC24 instead. The instruction and implicit
REL addend are identical for ordinary ARM B/BL; do not convert BLX or
other instructions. No original object or ROM is used by this step.
"""
import pathlib, struct, subprocess, sys
assembler, source, output = sys.argv[1:]
path = pathlib.Path(output)
path.parent.mkdir(parents=True, exist_ok=True)
subprocess.run([assembler, '--target=arm-none-eabi', '-mcpu=arm946e-s', '-c', source, '-o', output], check=True)
b = bytearray(path.read_bytes())
assert b[:7] == b'\x7fELF\x01\x01\x01'
_, _, _, _, _, _, shoff, _, _, _, _, shentsize, shnum, _ = struct.unpack_from('<16sHHIIIIIHHHHHH', b)
sections = [struct.unpack_from('<10I', b, shoff + n*shentsize) for n in range(shnum)]
for s in sections:
    if s[1] != 9: continue  # SHT_REL
    target = sections[s[7]]
    for pos in range(s[4], s[4]+s[5], 8):
        off, info = struct.unpack_from('<II', b, pos)
        if info & 255 not in (28, 29): continue
        word = struct.unpack_from('<I', b, target[4]+off)[0]
        if word & 0x0e000000 != 0x0a000000 or word >> 28 == 15:
            raise ValueError(f'Unsupported ARM branch relocation at {source}:{off:#x}')
        struct.pack_into('<I', b, pos+4, (info & ~255) | 1)
path.write_bytes(b)

# The remaining mixed ARM/Thumb units use the original pre-EABI RELA convention.
# Modern ELF Thumb functions have bit 0 set in st_value; the original MW linker
# uses an even symbol address and ARM/Thumb mapping symbols instead. Converting
# explicit branch relocations to RELA also avoids its different REL Thumb addend
# interpretation. Only opt-in sources use this compatibility path.
if 'YW2E matching ARM/Thumb source.' in pathlib.Path(source).read_text():
    # Read section names and mapping information without consulting original objects.
    header = struct.unpack_from('<16sHHIIIIIHHHHHH', b)
    strtab = sections[header[13]]
    def secname(s):
        start = strtab[4] + s[0]
        return bytes(b[start:b.index(0, start)]).decode()
    for s in sections:
        if s[1] != 2: continue
        for pos in range(s[4], s[4]+s[5], 16):
            n, v, z, info, other, ndx = struct.unpack_from('<IIIBBH', b, pos)
            if info & 15 == 2 and ndx not in (0, 0xfff1, 0xfff2) and v & 1:
                struct.pack_into('<I', b, pos+4, v & ~1)
    for i, s in enumerate(sections):
        if s[1] != 9: continue
        target = sections[s[7]]
        if secname(target) not in ('.text', '.init'): continue
        rela = bytearray()
        for pos in range(s[4], s[4]+s[5], 8):
            off, info = struct.unpack_from('<II', b, pos)
            typ = info & 255
            word = struct.unpack_from('<I', b, target[4]+off)[0]
            if typ == 1:
                imm = (word & 0xffffff) << 2
                add = imm - (1 << 26) if imm & (1 << 25) else imm
            elif typ == 10:
                hi, lo = struct.unpack_from('<HH', b, target[4]+off)
                # ARMv5TE BL uses a signed high 11-bit half and unsigned low half.
                imm = ((hi & 0x7ff) << 12) | ((lo & 0x7ff) << 1)
                add = imm - (1 << 23) if imm & (1 << 22) else imm
            elif typ == 2:
                add = struct.unpack_from('<i', b, target[4]+off)[0]
            else:
                raise ValueError(f'Unsupported legacy relocation {typ}: {source}:{off:#x}')
            rela.extend(struct.pack('<IIi', off, info, add))
        b.extend(b'\0' * (-len(b) % 4))
        newoff = len(b); b.extend(rela)
        # SHT_RELA; 12-byte entries. The section's existing string name is not
        # significant to the linker; append a correctly named string table below.
        x = list(s); x[1] = 4; x[4] = newoff; x[5] = len(rela); x[9] = 12
        sections[i] = tuple(x)
    strings = bytearray(b[strtab[4]:strtab[4]+strtab[5]])
    for i,s in enumerate(sections):
        if s[1] == 4 and secname(s).startswith('.rel.'):
            name = '.rela.' + secname(s)[5:]
            x = list(s); x[0] = len(strings); strings.extend(name.encode()+b'\0'); sections[i] = tuple(x)
    x = list(strtab); x[4] = len(b); x[5] = len(strings); b.extend(strings); sections[header[13]] = tuple(x)
    b.extend(b'\0' * (-len(b) % 4)); off = len(b)
    for s in sections: b.extend(struct.pack('<10I', *s))
    struct.pack_into('<I', b, 32, off) # e_shoff
    struct.pack_into('<I', b, 36, 0) # original pre-EABI e_flags
    path.write_bytes(b)
