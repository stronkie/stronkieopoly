#!/usr/bin/env python3
"""elf2hunk.py - turn the linked m68k ELF of Stronkie's Opoly into an Amiga
hunk executable (Kickstart 1.3+ compatible: HUNK_CODE / DATA / BSS / RELOC32,
memory type in the header table only).

The linker script (link.ld) puts every output section at its own base:
  .text      0x00000000  -> hunk CODE  (code, rodata, data)
  .bss       0x01000000  -> hunk BSS
  .chipdata  0x02000000  -> hunk DATA, chip memory
  .chipbss   0x03000000  -> hunk BSS,  chip memory
so a relocated 32-bit value tells by its top byte which hunk it points into.
Needs the ELF linked with --emit-relocs.
  elf2hunk.py in.elf out.exe
"""
import struct, sys
from elftools.elf.elffile import ELFFile

SECTS = [('.text', 0x3e9, 0), ('.bss', 0x3eb, 0), ('.chipdata', 0x3ea, 1 << 30), ('.chipbss', 0x3eb, 1 << 30)]
R_68K_32, R_68K_PC32, R_68K_PC16, R_68K_PC8 = 1, 4, 5, 6


def main(src, dst, withsyms=False):
    elf = ELFFile(open(src, 'rb'))
    symtab0 = elf.get_section_by_name('.symtab')
    present = []
    for name, typ, mem in SECTS:
        s = elf.get_section_by_name(name)
        if s is not None and s['sh_size'] > 0:
            present.append((name, typ, mem, s))
    base2hunk = {}
    for i, (name, typ, mem, s) in enumerate(present):
        base2hunk[s['sh_addr'] >> 24] = i
    datas = []
    relocs = []
    for i, (name, typ, mem, s) in enumerate(present):
        size = (s['sh_size'] + 3) & ~3
        data = bytearray(s.data()) if typ != 0x3eb else None
        if data is not None:
            data += b'\0' * (size - len(data))
        rel = {}
        rs = elf.get_section_by_name('.rela' + name)
        if rs is not None:
            symtab = elf.get_section(rs['sh_link'])
            for r in rs.iter_relocations():
                t = r['r_info_type']
                off = r['r_offset'] - s['sh_addr']
                if t == R_68K_32:
                    v = struct.unpack('>I', data[off:off + 4])[0]
                    tgt = v >> 24
                    if tgt not in base2hunk:
                        sys.exit('reloc at %s+%x to unknown base %08x' % (name, off, v))
                    data[off:off + 4] = struct.pack('>I', v & 0xffffff)
                    if off & 1:
                        sys.exit('odd reloc offset %s+%x' % (name, off))
                    rel.setdefault(base2hunk[tgt], []).append(off)
                elif t in (R_68K_PC32, R_68K_PC16, R_68K_PC8):
                    sym = symtab.get_symbol(r['r_info_sym'])
                    shn = sym['st_shndx']
                    if isinstance(shn, int) and shn != 0:
                        tsec = elf.get_section(shn)
                        out = None
                        for nm, _, _, ss in present:
                            if ss['sh_addr'] <= sym['st_value'] + r['r_addend'] < ss['sh_addr'] + max(ss['sh_size'], 1) + 4:
                                out = nm
                        if out != name and tsec.name != name:
                            sys.exit('pc-relative reloc from %s+%x into %s' % (name, off, tsec.name))
                elif t == 0:
                    pass
                else:
                    sys.exit('unsupported reloc type %d at %s+%x' % (t, name, off))
        datas.append((typ, mem, size, data))
        relocs.append(rel)
    out = bytearray(struct.pack('>II', 0x3f3, 0))
    out += struct.pack('>III', len(datas), 0, len(datas) - 1)
    for typ, mem, size, data in datas:
        out += struct.pack('>I', (size // 4) | mem)
    for hi, ((typ, mem, size, data), rel) in enumerate(zip(datas, relocs)):
        out += struct.pack('>II', typ, size // 4)
        if data is not None:
            out += data
        if rel:
            out += struct.pack('>I', 0x3ec)
            for tgt in sorted(rel):
                offs = sorted(rel[tgt])
                out += struct.pack('>II', len(offs), tgt)
                for o in offs:
                    out += struct.pack('>I', o)
            out += struct.pack('>I', 0)
        if withsyms and symtab0 is not None:
            sec = present[hi][3]
            lo, hi2 = sec['sh_addr'], sec['sh_addr'] + sec['sh_size']
            syms = []
            for sy in symtab0.iter_symbols():
                if sy.name and sy['st_info']['type'] in ('STT_OBJECT', 'STT_FUNC', 'STT_NOTYPE') and lo <= sy['st_value'] < hi2 and isinstance(sy['st_shndx'], int):
                    syms.append((sy.name, sy['st_value'] - lo))
            if syms:
                out += struct.pack('>I', 0x3f0)
                for n, v in syms:
                    b = n.encode()[:120]
                    b += b'\0' * ((4 - len(b) % 4) % 4)
                    out += struct.pack('>I', len(b) // 4) + b + struct.pack('>I', v)
                out += struct.pack('>I', 0)
        out += struct.pack('>I', 0x3f2)
    open(dst, 'wb').write(out)
    for (typ, mem, size, data), (name, _, _, _) in zip(datas, present):
        print('  %-10s %6d bytes%s' % (name, size, ' (chip)' if mem else ''))


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], '-sym' in sys.argv)
