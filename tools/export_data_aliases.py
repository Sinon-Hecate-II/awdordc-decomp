#!/usr/bin/env python3
"""Export original interior symbols from an intact compiler-emitted array or function.
Only append ELF string/symbol metadata. No allocated bytes or relocations are
changed, and no original ROM or original object is required at build time.
"""
import argparse
import json
import struct
from pathlib import Path
EH = struct.Struct('<16sHHIIIIIHHHHHH')
SH = struct.Struct('<10I')
SY = struct.Struct('<IIIBBH')

def export(blob, spec):
    h = list(EH.unpack_from(blob))
    if blob[:7] != b'\x7fELF\x01\x01\x01' or h[1:3] != [1,40] or h[10] or h[11] != SH.size:
        raise ValueError('expected ARM ELF32 relocatable object')
    sections = [list(SH.unpack_from(blob,h[6]+i*SH.size)) for i in range(h[12])]
    tabs = [i for i,s in enumerate(sections) if s[1]==2]
    if len(tabs)!=1: raise ValueError('expected one symbol table')
    si=tabs[0]; ti=sections[si][6]
    def payload(i):
        s=sections[i];return blob[s[4]:s[4]+s[5]]
    strings=bytearray(payload(ti)); syms=list(SY.iter_unpack(payload(si)))
    def name(s):return strings[s[0]:strings.index(0,s[0])].decode()
    matches=[s for s in syms if name(s)==spec['base'] and 0<s[5]<len(sections)]
    if len(matches)!=1: raise ValueError('base object is not uniquely defined')
    base=matches[0]; size=spec['size']
    kind = spec.get("kind", "data")
    if kind not in ("data", "function"): raise ValueError("unsupported alias kind")
    typ = 2 if kind == "function" else 1
    if base[2]!=size or base[3]&15!=typ or base[1]+size>sections[base[5]][5]:
        raise ValueError(f'base object has unexpected size/layout: {base}')
    if kind == "function":
        # Only restore a boundary in an intact executable section. The original
        # extra label names a compiler-emitted trailing epilogue, not a C body.
        section = sections[base[5]]
        if section[2]&6 != 6 or base[1] != 0 or section[5] != size:
            raise ValueError("expected an intact executable function section")
        if spec.get("base_legacy_size", size) == size:
            raise ValueError("function aliases must partition the original extent")
        for alias in spec["aliases"]:
            if alias["offset"] % 4 or alias["size"] != 4 or alias["offset"] + 4 != size:
                raise ValueError("only a single trailing ARM epilogue label is supported")
            if payload(base[5])[alias["offset"]:alias["offset"]+4].hex() != alias["expected_bytes"]:
                raise ValueError("compiler-emitted epilogue changed")
    existing={name(s) for s in syms}; new=bytearray(payload(si))
    # The legacy linker rejects overlapping symbol extents even though ELF permits
    # them. Match the original extent partition while retaining the full C array.
    legacy_size=spec.get('base_legacy_size',size)
    if not 0<legacy_size<=size: raise ValueError('invalid legacy base extent')
    if legacy_size!=size:
        spans=sorted([(0,legacy_size)]+[(a['offset'],a['offset']+a['size']) for a in spec['aliases']])
        if spans[0][0]!=0 or spans[-1][1]!=size or any(a[1]!=b[0] for a,b in zip(spans,spans[1:])):
            raise ValueError('legacy extents must exactly partition the compiled symbol')
        struct.pack_into('<I',new,syms.index(base)*SY.size+8,legacy_size)
    for alias in spec['aliases']:
        n,off,z=alias['name'],alias['offset'],alias['size']
        if n in existing or off<0 or z<0 or off+z>size: raise ValueError(f'invalid interior alias {alias}')
        existing.add(n); pos=len(strings);strings.extend(n.encode()+b'\0')
        new.extend(SY.pack(pos,base[1]+off,z,0x10 | typ,0,base[5]))
    out=bytearray(blob)
    for i,data in [(ti,strings),(si,new)]:
        out.extend(b'\0'*(-len(out)%max(1,sections[i][8])))
        sections[i][4]=len(out);sections[i][5]=len(data);out.extend(data)
    out.extend(b'\0'*(-len(out)%4));h[6]=len(out)
    for s in sections:out.extend(SH.pack(*s))
    EH.pack_into(out,0,*h)
    return bytes(out)

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('object',type=Path);p.add_argument('manifest',type=Path);p.add_argument('source');a=p.parse_args()
    spec=json.loads(a.manifest.read_text())[a.source.replace(chr(92), "/")]; result=export(a.object.read_bytes(),spec)
    temp=a.object.with_suffix('.aliases.tmp');temp.write_bytes(result);temp.replace(a.object)
if __name__=='__main__':main()
