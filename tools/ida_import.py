# Apply the repo's names, types and prototypes to an IDA 9 database of the game (IDAPython).
#
# Open the decrypted EBOOT.BIN (or build/is/is.elf) in IDA and run File > Script file > tools/ida_import.py, or
# headless: idat -A -S"tools/ida_import.py [--dry-run] [--game is|ep] [--base ADDR] [--no-types]" DB.i64
#
# Reads include/p2_structs.h, include/psp_types.h, include/<game>/**/*.h and config/<game>/symbol_addrs.txt from
# the repo holding this file. Repo names win over the database's. Repo addresses are the image at 0x08804000;
# --base is where the database has it (default: the start of its first segment). --dry-run parses into a
# scratch type library and counts what would change, writing nothing to the database.

import bisect
import os
import re

import ida_auto
import ida_bytes
import ida_funcs
import ida_ida
import ida_idaapi
import ida_kernwin
import ida_name
import ida_segment
import ida_typeinf
import idc

REPO_BASE = 0x08804000
SYMBOL = re.compile(r"^(\w+) = 0x([0-9A-Fa-f]+);(?: // (.*))?$")
DIRECTIVE = re.compile(r"^\s*#\s*(\w+)\s*(.*?)\s*(?:/\*.*)?$")
DEFINE = re.compile(r"^(\w+)(\s+(.*))?$")


def parse_args(argv):
    opts = {"dry_run": False, "game": "is", "base": None, "types": True}
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--dry-run":
            opts["dry_run"] = True
        elif a == "--no-types":
            opts["types"] = False
        elif a in ("--game", "--base") and i + 1 < len(argv):
            i += 1
            opts[a[2:]] = argv[i] if a == "--game" else int(argv[i], 0)
        else:
            raise ValueError("unknown argument %s" % a)
        i += 1
    return opts


class Preprocessor:
    """Enough of the C preprocessor for the repo headers: include guards, #ifdef blocks, #include of
    repo headers, object-like #define. Function-like macros are dropped (declarations do not use them)."""

    def __init__(self, include_dir, defines):
        self.include_dir = include_dir
        self.macros = dict.fromkeys(defines, "1")
        self.seen = set()

    def is_true(self, directive, arg):
        if directive == "ifdef":
            return arg in self.macros
        if directive == "ifndef":
            return arg not in self.macros
        m = re.match(r"^(!?)\s*defined\s*\(?\s*(\w+)\s*\)?$", arg)
        if m:
            return (arg.startswith("!")) != (m.group(2) in self.macros)
        return arg.strip() not in ("0", "")

    def run(self, name):
        path = os.path.join(self.include_dir, name)
        if path in self.seen or not os.path.exists(path):
            return ""
        self.seen.add(path)
        out = []
        stack = []    # (taking, any branch taken)
        with open(path, encoding="utf-8") as f:
            for line in f:
                m = DIRECTIVE.match(line)
                active = all(s[0] for s in stack)
                if not m:
                    if active:
                        out.append(line)
                    continue
                directive, arg = m.group(1), m.group(2)
                if directive in ("if", "ifdef", "ifndef"):
                    taking = active and self.is_true(directive, arg)
                    stack.append([taking, taking])
                elif directive == "else":
                    outer = all(s[0] for s in stack[:-1])
                    stack[-1][0] = outer and not stack[-1][1]
                elif directive == "endif":
                    stack.pop()
                elif not active:
                    continue
                elif directive == "include":
                    out.append(self.run(arg.strip('"<>')))
                elif directive == "define":
                    d = DEFINE.match(arg)
                    if d and "(" not in d.group(1):
                        self.macros[d.group(1)] = d.group(3) or ""
        return "".join(out)

    def expand(self, text):
        values = {k: v for k, v in self.macros.items() if v and v != "1"}
        if not values:
            return text
        pattern = re.compile(r"\b(%s)\b" % "|".join(map(re.escape, values)))
        return pattern.sub(lambda m: values[m.group(1)], text)


def read_symbols(path):
    symbols = []
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = SYMBOL.match(line.strip())
            if m:
                attrs = dict(a.split(":", 1) for a in (m.group(3) or "").split() if ":" in a)
                symbols.append((m.group(1), int(m.group(2), 16), attrs))
    return symbols


def get_declared_name(text):
    """The name a declaration declares: a function, a function pointer or an array."""
    if "{" in text:    # a global of an unnamed struct type
        return re.search(r"\}\s*\**\s*(\w+)", text).group(1)
    paren = text.find("(")
    if paren < 0:
        return re.match(r"^.*?(\w+)\s*[\[;]", text).group(1)
    m = re.match(r"\(\s*\*\s*(\w+)", text[paren:])
    return m.group(1) if m else re.search(r"(\w+)\s*$", text[:paren]).group(1)


def read_declarations(header_dir):
    """Each declaration line of the generated unit headers: (name, text without extern)."""
    decls = []
    for root, _, files in os.walk(header_dir):
        for fn in sorted(files):
            if not fn.endswith(".h"):
                continue
            with open(os.path.join(root, fn), encoding="utf-8") as f:
                for line in f:
                    line = line.strip()
                    if not line.endswith(";") or line.startswith(("#", "/*", "typedef")):
                        continue
                    text = line[len("extern "):] if line.startswith("extern ") else line
                    decls.append((get_declared_name(text), text))
    return decls


def get_image_base(opts):
    if opts["base"] is not None:
        return opts["base"]
    seg = ida_segment.getnseg(0)
    if seg is None:
        raise RuntimeError("the database has no segments")
    return seg.start_ea


def import_types(text, dry_run):
    """Parses the struct and enum headers into the database's types (dry run: a scratch library)."""
    til = ida_typeinf.get_idati()
    if dry_run:
        til = ida_typeinf.new_til("p2_dry_run.til", "p2 dry run")
        til.cc = ida_typeinf.get_idati().cc
    errors = ida_typeinf.parse_decls(til, text, None, ida_typeinf.HTI_DCL)
    return til, errors


def fix_for_ida(text):
    """IDA's parser reserves C++ keywords and lacks GCC's va_list builtin; a member named try becomes try_."""
    text = re.sub(r"\b(try|catch|throw|new|delete|this|class|template|operator|virtual|namespace)(\s*[\[;])", r"\1_\2", text)
    return "typedef char *__builtin_va_list;\n" + text


def split_declarations(text):
    """Top-level declarations of TEXT, comments removed."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    decls, depth, start = [], 0, 0
    for i, c in enumerate(text):
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        elif c == ";" and depth == 0:
            decls.append(text[start:i + 1].strip())
            start = i + 1
    return decls


def find_type_errors(text):
    """The declarations IDA's parser rejects, parsed one by one into a scratch library."""
    til = ida_typeinf.new_til("p2_check.til", "p2 check")
    til.cc = ida_typeinf.get_idati().cc
    bad = [d for d in split_declarations(text) if ida_typeinf.parse_decls(til, d, None, ida_typeinf.HTI_DCL) != 0]
    ida_typeinf.free_til(til)
    return bad


def check_sizes(text, til):
    """Struct sizes IDA computes against the size comment the export writes after each typedef."""
    bad = []
    for m in re.finditer(r"\}\s*(\w+);\s*/\*\s*0x([0-9A-Fa-f]+)\s*\*/", text):
        tif = ida_typeinf.tinfo_t()
        if tif.get_named_type(til, m.group(1)) and tif.get_size() != int(m.group(2), 16):
            bad.append("%s: 0x%X, header 0x%s" % (m.group(1), tif.get_size(), m.group(2)))
    return bad


def set_compiler():
    """A new database of the PRX may have no compiler set; the headers need 32-bit int and pointers."""
    if ida_ida.inf_get_cc_id() != ida_typeinf.COMP_UNK:
        return
    cc = ida_typeinf.compiler_info_t()
    cc.id = ida_typeinf.COMP_GNU
    cc.cm = ida_typeinf.CM_N32_F48 | ida_typeinf.CM_CC_CDECL
    cc.size_i, cc.size_b, cc.size_e, cc.defalign = 4, 1, 4, 0
    cc.size_s, cc.size_l, cc.size_ll, cc.size_ldbl = 2, 4, 8, 8
    ida_typeinf.set_compiler(cc, ida_typeinf.SETCOMP_OVERRIDE)


def apply_names(symbols, delta, dry_run):
    counts = {"named": 0, "same": 0, "funcs": 0, "missing": 0, "failed": 0}
    for name, addr, attrs in symbols:
        ea = addr + delta
        if not ida_segment.getseg(ea):
            counts["missing"] += 1
            continue
        if ida_name.get_name(ea) == name:
            counts["same"] += 1
        elif dry_run:
            counts["named"] += 1
        else:
            other = ida_name.get_name_ea(ida_idaapi.BADADDR, name)
            if other != ida_idaapi.BADADDR and other != ea:
                ida_name.set_name(other, "", ida_name.SN_NOWARN)
            if ida_bytes.is_tail(ida_bytes.get_flags(ea)):    # inside an item the analysis made: the symbol starts one
                ida_bytes.del_items(ea, ida_bytes.DELIT_SIMPLE, 1)
            if ida_name.set_name(ea, name, ida_name.SN_NOWARN | ida_name.SN_NOCHECK):
                counts["named"] += 1
            else:
                counts["failed"] += 1
                if counts["failed"] <= 10:
                    print("  not named: %s at 0x%08X (%s)" % (name, ea, ida_name.get_name(ea) or "no name"))
        func = ida_funcs.get_func(ea)
        if attrs.get("type") == "func" and (not func or func.start_ea != ea):
            counts["funcs"] += 1
            if not dry_run:
                size = int(attrs["size"], 0) if "size" in attrs else 0
                if func and ida_funcs.get_func_chunknum(func, ea) > 0:    # the analysis made it a tail of another
                    ida_funcs.remove_func_tail(func, ida_funcs.get_fchunk(ea).start_ea)
                elif func:    # the analysis ran this function into the one before it
                    ida_funcs.set_func_end(func.start_ea, ea)
                elif ida_bytes.is_data(ida_bytes.get_flags(ea)):    # the analysis made it data
                    ida_bytes.del_items(ea, ida_bytes.DELIT_SIMPLE, size or 4)
                ida_funcs.add_func(ea, ea + size if size else ida_idaapi.BADADDR)
    return counts


def apply_declarations(decls, addrs, delta, til, dry_run):
    counts = {"applied": 0, "untyped": 0, "unknown": 0, "unparsed": 0, "overlaps": 0, "failed": 0}
    errors = []
    starts = sorted(a + delta for a in addrs.values())
    for name, text in decls:
        if re.match(r"^void \w+;$", text):    # a global the export has no type for
            counts["untyped"] += 1
            continue
        key = name if name in addrs else "_" + name    # the headers drop a leading underscore of some SDK names
        label = re.match(r"^D_([0-9A-F]{8})$", name)    # splat's label of unnamed data
        ea = (addrs[key] + delta if key in addrs else int(label.group(1), 16) + delta if label
              else ida_name.get_name_ea(ida_idaapi.BADADDR, name))
        if ea == ida_idaapi.BADADDR:
            counts["unknown"] += 1
            continue
        tif = ida_typeinf.tinfo_t()
        if ida_typeinf.parse_decl(tif, til, text, ida_typeinf.PT_SIL) is None:
            counts["unparsed"] += 1
            errors.append(text)
            continue
        if not tif.is_func():
            size = tif.get_size()
            if tif.is_array() and size in (0, ida_idaapi.BADADDR):    # unsized: apply its element type
                tif = tif.get_array_element()
                size = tif.get_size()
            # a type larger than the gap to the next symbol would delete that symbol's name
            later = starts[bisect.bisect_right(starts, ea):]
            if later and ea + size > later[0]:
                counts["overlaps"] += 1
                if counts["overlaps"] <= 10:
                    print("  overlaps the next symbol: %s (0x%X bytes at 0x%08X)" % (text, size, ea))
                continue
            if not dry_run:    # clear the items the analysis made there
                ida_bytes.del_items(ea, ida_bytes.DELIT_SIMPLE, size)
        if dry_run or ida_typeinf.apply_tinfo(ea, tif, ida_typeinf.TINFO_DEFINITE):
            counts["applied"] += 1
        else:
            counts["failed"] += 1
            if counts["failed"] <= 10:
                print("  not applied: %s at 0x%08X" % (text, ea))
    return counts, errors


def main(argv):
    opts = parse_args(argv)
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    game, dry_run = opts["game"], opts["dry_run"]
    include = os.path.join(repo, "include")
    delta = get_image_base(opts) - REPO_BASE
    print("ida_import: repo %s, game %s, image at 0x%08X%s" % (repo, game, REPO_BASE + delta, ", dry run" if dry_run else ""))

    symbols = read_symbols(os.path.join(repo, "config", game, "symbol_addrs.txt"))
    print("names: %s" % apply_names(symbols, delta, dry_run))

    til = None if dry_run else ida_typeinf.get_idati()
    pp = Preprocessor(include, ["P2_EP", "P2_GAME_EP"] if game == "ep" else [])
    if opts["types"]:
        if not dry_run:
            set_compiler()
        text = fix_for_ida(pp.expand(pp.run("p2_structs.h") + pp.run("psp_types.h")))
        til, errors = import_types(text, dry_run)
        print("types: %d declarations parsed, %d errors" % (text.count(";"), errors))
        if errors and dry_run:
            for decl in find_type_errors(text)[:20]:
                print("  not parsed: %s" % " ".join(decl.split())[:200])
        sizes = check_sizes(text, til)
        print("struct sizes: %d differ from the headers" % len(sizes))
        for line in sizes[:10]:
            print("  " + line)
    decls = read_declarations(os.path.join(include, game))
    addrs = {name: addr for name, addr, _ in symbols}
    counts, errors = apply_declarations([(n, pp.expand(t)) for n, t in decls], addrs, delta, til, dry_run)
    print("prototypes and globals: %s" % counts)
    for text in errors[:20]:
        print("  not parsed: %s" % text)
    if dry_run and opts["types"]:
        ida_typeinf.free_til(til)


if __name__ == "__main__":
    ida_auto.auto_wait()
    try:
        main(idc.ARGV[1:] if len(idc.ARGV) > 1 else [])
    finally:
        if ida_kernwin.cvar.batch:    # headless (idat -A): save and exit
            idc.qexit(0)
