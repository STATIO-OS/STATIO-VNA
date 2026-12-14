#!/usr/bin/env python3
"""List the English strings in the STATIO VNA interface, exactly as the
firmware sees them (adjacent literals joined, DOT and OHM expanded), so the
translation table can be checked against the code.

    python3 tools/lang_keys.py            # prints one key per line, escaped

Copyright (c) 2026 Anthony "K4DIA" Pelfanio. GPL-3.0.
"""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = [os.path.join(HERE, "..", "src", "sv_ui.c")]
MACROS = {"DOT": " \x80 ", "OHM": "\x7f"}
TOKEN = re.compile(r'"((?:[^"\\]|\\.)*)"|\b(DOT|OHM)\b')


def unescape(s):
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c == "\\" and i + 1 < len(s):
            n = s[i + 1]
            if n == "x":
                j = i + 2
                while j < len(s) and j < i + 4 and s[j] in "0123456789abcdefABCDEF":
                    j += 1
                out.append(chr(int(s[i + 2:j], 16))); i = j; continue
            out.append({"n": "\n", "t": "\t", '"': '"', "\\": "\\", "'": "'"}.get(n, n)); i += 2; continue
        out.append(c); i += 1
    return "".join(out)


def keys():
    found = []
    for fn in SRC:
        text = open(fn, encoding="utf-8").read()
        text = re.sub(r"/\*.*?\*/", lambda m: " " * len(m.group(0)), text, flags=re.S)
        text = re.sub(r"//[^\n]*", "", text)
        pos, cur, last_end = 0, None, -1
        for m in TOKEN.finditer(text):
            between = text[last_end:m.start()] if last_end >= 0 else ""
            piece = unescape(m.group(1)) if m.group(1) is not None else MACROS[m.group(2)]
            if cur is not None and between.strip() == "":
                cur += piece
            else:
                if cur is not None: found.append(cur)
                cur = piece
            last_end = m.end()
        if cur is not None: found.append(cur)
    seen, out = set(), []
    for k in found:
        if re.search(r"[A-Za-z]{2,}", k) and not k.endswith(".h") and k not in seen:
            seen.add(k); out.append(k)
    return out


def esc(k):
    k = re.sub("\x1f(\\w+)\x1f", r"[\1]", k)          # context marker: [ctx]TEXT
    return k.replace("\\", "\\\\").replace("\n", "\\n").replace("\x80", "·").replace("\x7f", "Ω")


if __name__ == "__main__":
    for k in keys():
        print(esc(k))
