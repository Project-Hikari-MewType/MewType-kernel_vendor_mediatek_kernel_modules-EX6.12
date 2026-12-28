# SPDX-License-Identifier: GPL-2.0

import os
import re
import struct
import sys
import tempfile

ELF64_LE_IDENT = b"\x7fELF\x02\x01"
EM_AARCH64 = 183
SHT_RELA = 4
SHT_NOBITS = 8
SHF_EXECINSTR = 0x4
OLD_CANARY_OFFSET = 0x620
MRS_SP_EL0_MASK = 0xFFFFFFE0
MRS_SP_EL0_VAL = 0xD5384100
LDR_X_IMM_MASK = 0xFFC00000
LDR_X_IMM_VAL = 0xF9400000
LOOKAHEAD_INSNS = 8
CANARY_DEFINE_RE = re.compile(
    r"^\s*#\s*define\s+TSK_STACK_CANARY\s+(0[xX][0-9a-fA-F]+|\d+)\b"
)


def parse_canary_offset(path):
    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            m = CANARY_DEFINE_RE.match(line)
            if m:
                return int(m.group(1), 0)
    return None


def is_branch_insn(insn):
    if (insn & 0x7C000000) == 0x14000000:
        return True
    if (insn & 0xFF000010) == 0x54000000:
        return True
    if (insn & 0x7E000000) == 0x34000000:
        return True
    if (insn & 0x7E000000) == 0x36000000:
        return True
    if (insn & 0xFE000000) == 0xD6000000:
        return True
    return False


def overwrites_reg(insn, reg):
    rd = insn & 0x1F
    rn = (insn >> 5) & 0x1F
    if (insn & 0x1C000000) == 0x10000000:
        return rd == reg
    if (insn & 0x0E000000) == 0x0A000000:
        return rd == reg
    if (insn & 0xFFF00000) == 0xD5300000:
        return rd == reg
    if (insn & 0x0A000000) == 0x08000000 and (insn & (1 << 26)) == 0:
        if (insn & 0x3B000000) == 0x18000000:
            return ((insn >> 30) & 0x3) != 0x3 and rd == reg
        if (insn & 0x3A000000) == 0x28000000:
            is_load = (insn & (1 << 22)) != 0
            writeback = ((insn >> 23) & 0x3) in (1, 3)
            if writeback and rn == reg:
                return True
            if is_load and (rd == reg or ((insn >> 10) & 0x1F) == reg):
                return True
            return False
        if (insn & 0x3B000000) in (0x38000000, 0x39000000):
            size = (insn >> 30) & 0x3
            opc = (insn >> 22) & 0x3
            is_imm_unsigned = (insn & (1 << 24)) != 0
            if not is_imm_unsigned and (insn & (1 << 21)) == 0:
                if ((insn >> 10) & 0x3) in (1, 3) and rn == reg:
                    return True
            is_load = opc != 0 and not (size == 3 and opc == 2)
            return is_load and rd == reg
    return False


def write_output(path, data):
    parent = os.path.dirname(os.path.abspath(path))
    if parent:
        os.makedirs(parent, exist_ok=True)
    fd, tmp_path = tempfile.mkstemp(prefix=".canary.", dir=parent)
    try:
        with os.fdopen(fd, "wb") as f:
            f.write(data)
        os.chmod(tmp_path, 0o644)
        os.replace(tmp_path, path)
    except Exception:
        if os.path.exists(tmp_path):
            os.unlink(tmp_path)
        raise


def patch_object(data, target_offset):
    if len(data) < 64 or data[:6] != ELF64_LE_IDENT:
        return
    e_machine = struct.unpack_from("<H", data, 18)[0]
    if e_machine != EM_AARCH64:
        return
    if target_offset % 8 != 0 or (target_offset >> 3) > 0xFFF:
        raise ValueError(
            f"invalid TSK_STACK_CANARY offset: {target_offset:#x}"
        )

    e_shoff = struct.unpack_from("<Q", data, 40)[0]
    e_shentsize, e_shnum = struct.unpack_from("<HH", data, 58)
    if e_shoff == 0 or e_shnum == 0:
        return
    if e_shentsize < 64 or e_shoff + e_shnum * e_shentsize > len(data):
        raise ValueError("corrupt ELF section header table")

    sections = []
    for idx in range(e_shnum):
        off = e_shoff + idx * e_shentsize
        sections.append(struct.unpack_from("<IIQQQQIIQQ", data, off))

    rela_offsets = {}
    for sec in sections:
        sh_type = sec[1]
        sh_offset = sec[4]
        sh_size = sec[5]
        sh_info = sec[7]
        sh_entsize = sec[9]
        if sh_type != SHT_RELA:
            continue
        if sh_entsize < 24 or sh_offset + sh_size > len(data):
            raise ValueError("corrupt ELF SHT_RELA section")
        target_relas = rela_offsets.setdefault(sh_info, set())
        for pos in range(0, sh_size - sh_entsize + 1, sh_entsize):
            r_offset = struct.unpack_from("<Q", data, sh_offset + pos)[0]
            target_relas.add(r_offset)

    new_imm12 = target_offset >> 3
    for idx, sec in enumerate(sections):
        sh_type = sec[1]
        sh_flags = sec[2]
        sh_offset = sec[4]
        sh_size = sec[5]
        if sh_type == SHT_NOBITS or (sh_flags & SHF_EXECINSTR) == 0:
            continue
        if sh_offset + sh_size > len(data):
            raise ValueError(f"corrupt ELF section {idx}")
        sec_relas = rela_offsets.get(idx, set())
        for pos in range(0, sh_size - 3, 4):
            insn = struct.unpack_from("<I", data, sh_offset + pos)[0]
            if (insn & MRS_SP_EL0_MASK) != MRS_SP_EL0_VAL:
                continue
            rt = insn & 0x1F
            if rt == 31:
                continue
            for step in range(1, LOOKAHEAD_INSNS + 1):
                next_pos = pos + step * 4
                if next_pos + 4 > sh_size:
                    break
                w = struct.unpack_from("<I", data, sh_offset + next_pos)[0]
                if (
                    (w & LDR_X_IMM_MASK) == LDR_X_IMM_VAL
                    and ((w >> 5) & 0x1F) == rt
                    and ((w >> 10) & 0xFFF) * 8 == OLD_CANARY_OFFSET
                ):
                    if next_pos in sec_relas:
                        raise ValueError(
                            f"relocation at section {idx} offset {next_pos:#x}"
                        )
                    patched = (w & ~(0xFFF << 10)) | (new_imm12 << 10)
                    struct.pack_into("<I", data, sh_offset + next_pos, patched)
                    break
                if is_branch_insn(w) or overwrites_reg(w, rt):
                    break


def main(argv):
    if len(argv) != 4:
        sys.stderr.write(
            f"usage: {argv[0]} <input.o_shipped> <output.o> <asm-offsets.h>\n"
        )
        return 1

    in_path, out_path, offsets_path = argv[1], argv[2], argv[3]
    try:
        target_offset = parse_canary_offset(offsets_path)
        with open(in_path, "rb") as f:
            data = bytearray(f.read())
        if target_offset is not None and target_offset != OLD_CANARY_OFFSET:
            patch_object(data, target_offset)
        write_output(out_path, data)
    except (OSError, ValueError) as exc:
        sys.stderr.write(f"{argv[0]}: {exc}\n")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
