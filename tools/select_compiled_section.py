#!/usr/bin/env python3
"""Select the intact CodeWarrior function section for a configured source unit.

Some original translation units contain a mixture of reconstructed C/C++ and
retained assembly. CodeWarrior emits each function in its own .text section,
and may additionally emit unused inline-method bodies, static data or exception
metadata that already have independent source definitions in the project.

This tool does NOT rewrite instructions, constants, or relocation addends.
It copies a single complete compiler-emitted executable section, its symbol
and mapping entries, and the relocation records. It rejects local references
into discarded sections; references to other public functions/data become
undefined external references so that the regular linker resolves them. It
cannot fabricate a match or patch bytes from the ROM. Only explicitly configured
units use it, and each must pass whole-ROM and symbol-address verification.
"""
import argparse
import struct
from pathlib import Path

EH = struct.Struct('<16sHHIIIIIHHHHHH')
SH = struct.Struct('<10I')
SY = struct.Struct('<IIIBBH')
REL = struct.Struct('<II')


def select(blob: bytes, symbol: str) -> bytes:
    h = list(EH.unpack_from(blob))
    if blob[:7] != b'\x7fELF\x01\x01\x01' or h[1:3] != [1, 40] or h[11] != SH.size or h[10]:
        raise ValueError('expected a 32-bit little-endian ARM relocatable ELF')
    sections = [list(SH.unpack_from(blob, h[6]+i*SH.size)) for i in range(h[12])]
    def data(i):
        s=sections[i]
        return blob[s[4]:s[4]+s[5]]
    def name(strings, off):
        return strings[off:strings.index(0, off)].decode()
    shstr=data(h[13]); names=[name(shstr,s[0]) for s in sections]
    symtabs=[i for i,s in enumerate(sections) if s[1]==2]
    if len(symtabs)!=1: raise ValueError('expected a single symbol table')
    st=symtabs[0]; strings=data(sections[st][6]); entries=[list(SY.unpack_from(data(st),i)) for i in range(0,sections[st][5],SY.size)]
    sn=[name(strings,s[0]) for s in entries]
    target=[i for i,s in enumerate(entries) if sn[i]==symbol and s[3]&15==2 and 0<s[5]<len(sections)]
    if len(target)!=1: raise ValueError('function not uniquely defined: '+symbol)
    idx=entries[target[0]][5]; sec=sections[idx]
    if names[idx]!='.text' or sec[1]!=1 or sec[2]&6!=6:
        raise ValueError('function is not in an executable .text section')
    if entries[target[0]][1]!=0 or entries[target[0]][2]>sec[5]:
        raise ValueError('function does not start at the selected section boundary')
    # All allocated symbols in the selected section are retained. References to
    # other public symbols are left to the linker. No reference to a private
    # helper or section-relative object can be silently redirected.
    keep={0}|{i for i,s in enumerate(entries) if s[5]==idx}
    reloc=[]
    for i,s in enumerate(sections):
        if s[1] not in (4,9) or s[7]!=idx: continue
        size=12 if s[1]==4 else 8
        if s[6]!=st or s[9]!=size: raise ValueError('unexpected relocation table')
        rr=data(i); items=[]
        for k in range(0,len(rr),size):
            off,info=REL.unpack_from(rr,k); si=info>>8; sym=entries[si]; ndx=sym[5]
            if off>=sec[5]: raise ValueError('relocation outside chosen section')
            if ndx not in (0,idx,0xfff1):
                if not sn[si] or sym[3]>>4 not in (1,2) or sym[3]&15==3:
                    raise ValueError('reference to discarded local/section symbol: '+sn[si])
            keep.add(si);items.append((off,info,rr[k+8:k+size]))
        reloc.append((i,items))
    # Locals must precede globals in the ELF symbol table.
    ordered=sorted(keep,key=lambda i:(entries[i][3]>>4!=0,i)); index={old:new for new,old in enumerate(ordered)}
    first_global=sum(entries[i][3]>>4==0 for i in ordered)
    symout=bytearray()
    for i in ordered:
        s=entries[i].copy(); ndx=s[5]
        if ndx==idx: s[5]=1
        elif ndx not in (0,0xfff1): s[1]=0;s[2]=0;s[5]=0
        symout.extend(SY.pack(*s))
    # Preserve the original string table: st_name offsets remain unchanged.
    out=bytearray(b'\0'*EH.size); outsecs=[[0]*10]; newstr=bytearray(b'\0')
    def emit(n,s,payload):
        s=s.copy(); s[0]=len(newstr);newstr.extend(n.encode()+b'\0'); align=max(1,s[8]);out.extend(b'\0'*(-len(out)%align));s[4]=len(out);s[5]=len(payload);out.extend(payload);outsecs.append(s)
    textsec=sec.copy();textsec[6]=0;textsec[7]=0;emit('.text',textsec,data(idx))
    for i,items in reloc:
        s=sections[i].copy(); s[6]=2+len(reloc);s[7]=1
        rr=b''.join(REL.pack(off,(index[info>>8]<<8)|(info&255))+add for off,info,add in items)
        emit(names[i],s,rr)
    stridx=3+len(reloc)
    emit('.symtab',[0,2,0,0,0,0,stridx,first_global,4,SY.size],symout)
    emit('.strtab',[0,3,0,0,0,0,0,0,1,0],strings)
    # Include the section-name string table's own name before writing it.
    shstridx=len(outsecs); pos=len(newstr);newstr.extend(b'.shstrtab\0');outsecs.append([pos,3,0,0,len(out),len(newstr),0,0,1,0]);out.extend(newstr)
    out.extend(b'\0'*(-len(out)%4));h[6]=len(out);h[12]=len(outsecs);h[13]=shstridx
    for s in outsecs:out.extend(SH.pack(*s))
    EH.pack_into(out,0,*h)
    return bytes(out)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('object',type=Path);parser.add_argument('symbol')
    args=parser.parse_args();output=select(args.object.read_bytes(),args.symbol)
    temp=args.object.with_suffix('.selected.tmp');temp.write_bytes(output);temp.replace(args.object)


if __name__=='__main__':main()
