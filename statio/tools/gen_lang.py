#!/usr/bin/env python3
"""Build STATIO.LNG, the STATIO VNA language file, from tools/lang/strings.tsv.

For each language it writes an "area" (string table, character lists,
advances, text) that the firmware copies into its reserved flash, and glyph
slabs for every character the built-in fonts lack, rendered for each of the
firmware's fonts:

  * accented Latin letters from the same IBM Plex fonts, and for Statio Block
    from its own capitals with the accent drawn above (or the cedilla below);
  * Chinese from Noto Sans SC and Japanese from Noto Sans JP (SIL OFL 1.1).

    python3 tools/gen_lang.py [out.lng]

Copyright (c) 2026 Anthony "K4DIA" Pelfanio. GPL-3.0.
"""
import os, re, struct, sys, unicodedata, zlib
from PIL import Image, ImageChops, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_fonts  # the firmware's built-in font list, in sv_font_t.id order

CJK_DIR = os.environ.get("CJK_FONTS", os.path.join(HERE, "cjk"))
CJK_TTF = {"zh": "NotoSansSC[wght].ttf", "ja": "NotoSansJP[wght].ttf"}
LANGS = ["en", "es", "de", "fr", "zh", "ja", "it", "pt"]          # index = SV_LANG_*
NAMES = ["ENGLISH", "ESPAÑOL", "DEUTSCH", "FRANÇAIS", "中文", "日本語", "ITALIANO", "PORTUGUÊS"]
NAMES_SCRIPT = {"中": "zh", "文": "zh", "日": "ja", "本": "ja", "語": "ja"}
AREA_MAX = 12288
CACHE_MAX = 992        # largest glyph slot the firmware cache takes (PC_SZ in sv_lang.c)
SMALL_MAX = 152        # PA_SZ: the slot size the busiest fonts must fit

# CJK size and weight per built-in font (sv_font_t.id); 0 = not used
CJK_STYLE = {1: (34, "Bold"), 2: (18, "Bold"), 3: (15, "Bold"), 4: (15, "Medium"),
             5: (12, "Medium"), 6: (14, "Regular"), 7: (16, "Medium"), 8: (11, "Medium")}
SPACING_MARK = {"́": "´", "̀": "`", "̂": "ˆ", "̈": "¨",
                "̃": "˜", "̧": "¸", "̊": "˚"}
COMPOSE = {"ß": "SS", "Œ": "OE", "œ": "OE"}


def is_cjk(cp):
    return 0x2E80 <= cp <= 0x9FFF or 0xF900 <= cp <= 0xFAFF or 0xFF00 <= cp <= 0xFFEF or 0x3000 <= cp <= 0x303F


def encode(s):
    """Text as the firmware stores it: \\n, the middle dot and ohm as single bytes."""
    s = s.replace("\\n", "\n")
    s = re.sub(r"^\[(\w+)\]", "\x1f\\1\x1f", s)      # context marker, see sv_tr()
    out = bytearray()
    for ch in s:
        if ch == "·": out += b"\x80"
        elif ch == "Ω": out += b"\x7f"
        else: out += ch.encode("utf-8")
    return bytes(out)


def fnv(b):
    h = 2166136261
    for c in b:
        h ^= c; h = (h * 16777619) & 0xFFFFFFFF
    return h


def pack4(px):
    nib = [min(15, (v + 8) // 17) for v in px]
    if len(nib) % 2: nib.append(0)
    return bytes((nib[i] << 4) | nib[i + 1] for i in range(0, len(nib), 2))


def crop(im):
    box = im.getbbox()
    if not box: return None, (0, 0, 0, 0)
    return im.crop(box), box


class Fonts:
    def __init__(self):
        self.cache = {}

    def get(self, ttf, size, var=None):
        k = (ttf, size, var)
        if k not in self.cache:
            path = ttf if os.path.isabs(ttf) else os.path.join(HERE, ttf)
            f = ImageFont.truetype(path, size)
            if var: f.set_variation_by_name(var)
            self.cache[k] = f
        return self.cache[k]


FONTS = Fonts()


def render_plain(font, ch, base_ascent):
    """A character from a TTF placed the way gen_fonts places glyphs (pen at the line top)."""
    adv = int(round(font.getlength(ch)))
    asc = font.getmetrics()[0]
    W, H = adv + 40, asc * 3 + 40
    im = Image.new("L", (W, H), 0)
    ox, oy = 20, 20
    ImageDraw.Draw(im).text((ox, oy + base_ascent), ch, font=font, fill=255, anchor="ls")
    g, box = crop(im)
    if g is None: return dict(w=0, h=0, x=0, y=0, adv=adv, px=b"")
    return dict(w=g.width, h=g.height, x=box[0] - ox, y=box[1] - oy, adv=adv, px=pack4(list(g.tobytes())))


def render_statio(spec, ch):
    """Statio Block has capitals only and no accents: draw the base capital and add the mark."""
    name, ttf, size = spec[0], spec[1], spec[2]
    sf = FONTS.get(ttf, size)
    asc = sf.getmetrics()[0]
    up = COMPOSE.get(ch, ch.upper())
    if all(ord(c) in cmap(ttf) for c in up):
        return render_plain(sf, up, asc)
    dec = unicodedata.normalize("NFD", up)
    base, marks = dec[0], [m for m in dec[1:] if m in SPACING_MARK]
    if ord(base) not in cmap(ttf):                    # punctuation Statio lacks: IBM Plex SemiBold
        pf = FONTS.get("IBMPlexSansCondensed-SemiBold.ttf", size)
        return render_plain(pf, ch, asc)
    adv = int(round(sf.getlength(base)))
    W, H = adv + 60, size * 3 + 60
    im = Image.new("L", (W, H), 0)
    ox, oy = 30, 30
    ImageDraw.Draw(im).text((ox, oy + asc), base, font=sf, fill=255, anchor="ls")
    bb = im.getbbox()                                 # ink of the capital
    mf = FONTS.get("IBMPlexSansCondensed-SemiBold.ttf", max(8, int(size * 1.05)))
    gap = max(1, round(size * 0.08))
    cx = (bb[0] + bb[2]) / 2
    for m in marks:
        mi = Image.new("L", (size * 3, size * 3), 0)
        ImageDraw.Draw(mi).text((size, size * 2), SPACING_MARK[m], font=mf, fill=255, anchor="ls")
        mk = mi.crop(mi.getbbox())                    # ink of the mark only
        if m == "\u0327":                            # cedilla hangs below the baseline
            top = bb[3] - max(1, round(size * 0.04))
        else:
            top = bb[1] - gap - mk.height
        left = int(round(cx - mk.width / 2))
        region = im.crop((left, top, left + mk.width, top + mk.height))
        im.paste(ImageChops.lighter(region, mk), (left, top))
    g, box = crop(im)
    return dict(w=g.width, h=g.height, x=box[0] - ox, y=box[1] - oy, adv=adv, px=pack4(list(g.tobytes())))


_cmaps = {}
def cmap(ttf):
    if ttf not in _cmaps:
        from fontTools.ttLib import TTFont
        path = ttf if os.path.isabs(ttf) else os.path.join(HERE, ttf)
        _cmaps[ttf] = set(TTFont(path).getBestCmap().keys())
    return _cmaps[ttf]


def render(fid, spec, ch, script):
    """One character for one built-in font."""
    name, ttf, size = spec[0], spec[1], spec[2]
    cp = ord(ch)
    base_asc = FONTS.get(ttf, size).getmetrics()[0]
    if is_cjk(cp):
        sz, var = CJK_STYLE[fid]
        cf = FONTS.get(os.path.join(CJK_DIR, CJK_TTF[script]), sz, var)
        g = render_plain(cf, ch, base_asc)
        return g
    if name.startswith("sv_sb"):
        return render_statio(spec, ch)
    if cp in cmap(ttf):
        return render_plain(FONTS.get(ttf, size), ch, base_asc)
    pf = FONTS.get("IBMPlexSansCondensed-SemiBold.ttf", size)
    return render_plain(pf, ch, base_asc)


def build_set(lang_index, strings, chars, script_of):
    """An area (bytes) plus its glyph slabs (bytes, relative)."""
    specs = gen_fonts.FONTS
    nf = len(specs)
    lat = sorted(c for c in chars if not is_cjk(ord(c)))
    cjk = sorted(c for c in chars if is_cjk(ord(c)))
    order = lat + cjk
    slots, font_off, slabs, cjk_adv, lat_adv = [], [], bytearray(), [], []
    for fid, spec in enumerate(specs):
        if fid == 0 or not order:                     # sb74 shows digits only
            slots.append(0); font_off.append(0); cjk_adv.append(0); lat_adv.append([0] * len(lat)); continue
        recs = [render(fid, spec, ch, script_of(ch)) for ch in order]
        for r in recs:
            if r["w"] > 255 or r["h"] > 255: raise SystemExit(f"glyph too big in {spec[0]}")
        slot = 8 + max(len(r["px"]) for r in recs)
        slot = (slot + 3) & ~3
        off = len(slabs)
        for r in recs:
            rec = struct.pack("<BBbbB3x", r["w"], r["h"], r["x"], r["y"], min(255, r["adv"])) + r["px"]
            slabs += rec + b"\0" * (slot - len(rec))
        slots.append(slot); font_off.append(off)
        cjk_adv.append(max([r["adv"] for r, ch in zip(recs, order) if is_cjk(ord(ch))] or [0]))
        lat_adv.append([recs[i]["adv"] for i in range(len(lat))])

    # string table, sorted by hash
    items = []
    for en, tr in strings:
        k, v = encode(en), encode(tr)
        items.append((fnv(k), v, en))
    items.sort()
    hs = [h for h, _, _ in items]
    if len(set(hs)) != len(hs): raise SystemExit("hash collision in string table")
    blob, soff = bytearray(), []
    for _, v, _ in items:
        soff.append(len(blob)); blob += v + b"\0"

    hdr_size = 4 * 6 + 4 * 6 + 2 * nf + nf + 1 + 4 * nf
    hdr_size = (hdr_size + 3) & ~3
    o = hdr_size
    hash_off = o; o += 4 * len(hs)
    soff_off = o; o += 2 * len(soff)
    latcp_off = o; o += 2 * len(lat)
    cjkcp_off = o; o += 2 * len(cjk)
    latadv_off = o; o += nf * len(lat)
    o = (o + 3) & ~3
    blob_off = o; o += len(blob)
    total = (o + 3) & ~3
    if max(soff or [0]) > 0xFFFF: raise SystemExit("text too long for 16-bit offsets")

    def header(pack_id, glyph_base):
        h = struct.pack("<IIBBHHHII", 0x414C5653, pack_id, lang_index, nf, len(hs), len(lat), len(cjk), glyph_base, total)
        h += struct.pack("<6I", hash_off, soff_off, latcp_off, cjkcp_off, latadv_off, blob_off)
        h += struct.pack(f"<{nf}H", *slots) + bytes(cjk_adv) + b"\0" + struct.pack(f"<{nf}I", *font_off)
        return h + b"\0" * (hdr_size - len(h))

    body = bytearray()
    body += struct.pack(f"<{len(hs)}I", *hs)
    body += struct.pack(f"<{len(soff)}H", *soff)
    body += struct.pack(f"<{len(lat)}H", *[ord(c) for c in lat])
    body += struct.pack(f"<{len(cjk)}H", *[ord(c) for c in cjk])
    for fid in range(nf): body += bytes(lat_adv[fid])
    while (hdr_size + len(body)) % 4: body += b"\0"
    body += blob
    while (hdr_size + len(body)) % 4: body += b"\0"
    assert hdr_size + len(body) == total, (hdr_size + len(body), total)
    return dict(header=header, body=bytes(body), total=total, slabs=bytes(slabs), slots=slots,
                nchars=len(order), nstr=len(hs))


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "STATIO.LNG")
    rows = [l.rstrip("\n").split("\t") for l in open(os.path.join(HERE, "lang", "strings.tsv"), encoding="utf-8")]
    head, rows = rows[0], rows[1:]
    sets = {}
    for li, code in enumerate(LANGS):
        if code == "en": continue
        col = head.index(code)
        strings = [(r[0], r[col]) for r in rows if len(r) > col and r[col] and r[col] != r[0]]
        chars = set()
        for _, t in strings:
            for ch in t.replace("\\n", "\n"):
                if ord(ch) >= 0x81 and ch not in "·Ω": chars.add(ch)
        script = code if code in CJK_TTF else "zh"
        sets[code] = build_set(li, strings, chars, lambda ch, s=script: s)
        s = sets[code]
        print(f"{code}: {s['nstr']} strings, {s['nchars']} characters, area {s['total']} bytes, "
              f"glyphs {len(s['slabs'])} bytes, slots {s['slots']}")
        if s["total"] > AREA_MAX: raise SystemExit(f"{code} area too big for the {AREA_MAX}-byte flash area")
        if max(s["slots"]) > CACHE_MAX: raise SystemExit(f"{code}: a glyph slot is larger than the firmware cache")
        if max(s["slots"][3:7]) > SMALL_MAX: raise SystemExit(f"{code}: small-font slots exceed the small cache")
    name_chars = sorted(set(ch for n in NAMES for ch in n if ord(ch) >= 0x81))
    names = build_set(0, [], name_chars, lambda ch: NAMES_SCRIPT.get(ch, "zh"))

    # layout: header | names area | names slabs | per language: area | slabs
    PH = 4 + 4 + 2 + 2 + 4 + 4 + 8 * 12
    pos = PH
    layout = []
    names_area_off = pos; pos += names["total"]
    names_glyph = pos; pos += len(names["slabs"])
    for code in LANGS[1:]:
        s = sets[code]
        a = pos; pos += s["total"]
        g = pos; pos += len(s["slabs"])
        layout.append((code, a, g))

    def assemble(pack_id):
        b = bytearray()
        dirs = b""
        for li, code in enumerate(LANGS):
            ent = next((e for e in layout if e[0] == code), None)
            dirs += struct.pack("<4sII", code.encode(), ent[1] if ent else 0, sets[code]["total"] if ent else 0)
        dirs += b"\0" * (12 * (8 - len(LANGS)))
        b += struct.pack("<IIHHII", 0x504C5653, pack_id, 1, len(LANGS), names_area_off, names["total"]) + dirs
        assert len(b) == PH
        b += names["header"](pack_id, names_glyph) + names["body"] + names["slabs"]
        for code, a, g in layout:
            s = sets[code]
            assert len(b) == a
            b += s["header"](pack_id, g) + s["body"]
            assert len(b) == g
            b += s["slabs"]
        return bytes(b)

    draft = assemble(0)
    pack_id = zlib.crc32(draft[PH:]) or 1
    data = assemble(pack_id)
    with open(out, "wb") as f: f.write(data)
    print(f"names: {names['nchars']} characters, area {names['total']} bytes")
    print(f"wrote {out}: {len(data)} bytes, id {pack_id:08x}")


if __name__ == "__main__":
    main()
