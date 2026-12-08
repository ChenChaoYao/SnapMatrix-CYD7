#!/usr/bin/env python3
"""Subset LovyanGFX lgfx_efont_tw_16 & lgfx_efont_tw_24_b to characters used by SnapMatrix-CYD7."""

import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EFONT_C = os.path.join(
    ROOT,
    ".pio/libdeps/esp32-s3-cyd7/LovyanGFX/src/lgfx/Fonts/efont/lgfx_efont_tw.c",
)
SRC_DIR = os.path.join(ROOT, "src")
OUT_H = os.path.join(SRC_DIR, "SubsetFonts.h")
OUT_CPP = os.path.join(SRC_DIR, "SubsetFonts.cpp")

EXTRA_CHARS = (
    # Taiwan cities / counties & common place chars
    "臺台北新北桃園新竹苗栗臺中彰化南投雲林嘉義臺南高雄屏東宜蘭花蓮臺東澎湖金門連江基隆市縣區鄉鎮村里"
    # Weather descriptions & telemetry
    "晴朗多雲陰天毛毛雨陣雨小雨中雨大雨豪雨雷陣雨暴風雪霧霾微風強風潮濕乾燥悶熱寒冷舒適溫度濕度風速氣壓"
    # Printer / Klipper / Snapmaker / UI status terms
    "列印暫停完成取消待機休眠加熱調平校準擠出退料換料進料噴頭熱床腔溫風扇速度流量層數剩餘時間進度"
    "連線未連線異常警示錯誤成功失敗重啟更新設定儲存返回螢幕鏡像音量靜音整點報時"
    "開關啟用停用自動手動喚醒睡眠狀態機型名稱位址網路子網閘道穿透遠端本機印表機"
    # Dates, weekdays, numbers
    "日一二三四五六七八九十百千萬億零週星期年月日時分秒"
    # Punctuation & symbols
    "，。、：；！？（）「」『』【】…—–·•℃℉％～＋－×÷＝／＼"
)


def decode_c_string_literals(block: str) -> bytes:
    """Decode concatenated C string literals inside a byte array initializer."""
    out = bytearray()
    i = 0
    n = len(block)
    in_str = False
    while i < n:
        ch = block[i]
        if not in_str:
            if ch == '"':
                in_str = True
            i += 1
            continue

        if ch == '"':
            in_str = False
            i += 1
            continue

        if ch != "\\":
            out.append(ord(ch))
            i += 1
            continue

        i += 1
        if i >= n:
            break
        esc = block[i]
        if esc in "01234567":
            oct_digits = esc
            i += 1
            for _ in range(2):
                if i < n and block[i] in "01234567":
                    oct_digits += block[i]
                    i += 1
                else:
                    break
            out.append(int(oct_digits, 8))
        elif esc == "x":
            i += 1
            hex_digits = ""
            while i < n and block[i] in "0123456789abcdefABCDEF" and len(hex_digits) < 2:
                hex_digits += block[i]
                i += 1
            out.append(int(hex_digits, 16))
        elif esc == "n":
            out.append(0x0A)
            i += 1
        elif esc == "r":
            out.append(0x0D)
            i += 1
        elif esc == "t":
            out.append(0x09)
            i += 1
        elif esc == "a":
            out.append(0x07)
            i += 1
        elif esc == "b":
            out.append(0x08)
            i += 1
        elif esc == "f":
            out.append(0x0C)
            i += 1
        elif esc == "v":
            out.append(0x0B)
            i += 1
        else:
            out.append(ord(esc))
            i += 1
    return bytes(out)


def extract_font_bytes(c_text: str, symbol_name: str) -> bytes:
    pattern = re.compile(
        rf"PROGMEM\s+const\s+uint8_t\s+{re.escape(symbol_name)}\[(\d+)\]\s*="
    )
    m = pattern.search(c_text)
    if not m:
        raise RuntimeError(f"Could not find {symbol_name} in {EFONT_C}")
    expected_len = int(m.group(1))

    i = m.end()
    n = len(c_text)
    in_str = False
    while i < n:
        ch = c_text[i]
        if in_str:
            if ch == "\\":
                i += 2
                continue
            if ch == '"':
                in_str = False
            i += 1
        else:
            if ch == '"':
                in_str = True
                i += 1
            elif ch == ";":
                break
            else:
                i += 1

    data = decode_c_string_literals(c_text[m.end() : i])
    if len(data) == expected_len - 1:
        data = data + b"\x00"
    if len(data) != expected_len:
        raise RuntimeError(
            f"{symbol_name}: decoded {len(data)} bytes != expected {expected_len}"
        )
    return data


def collect_keep_codepoints() -> set[int]:
    keep = set()
    for p in sorted(glob.glob(os.path.join(SRC_DIR, "*"))):
        if not p.endswith((".h", ".cpp")):
            continue
        if os.path.basename(p).startswith("SubsetFonts."):
            continue
        txt = open(p, encoding="utf-8", errors="ignore").read()
        for m in re.finditer(r'"((?:\\.|[^"\\])*)"', txt):
            for ch in m.group(1):
                cp = ord(ch)
                if 0x100 <= cp <= 0xFFFF:
                    keep.add(cp)
    for ch in EXTRA_CHARS:
        cp = ord(ch)
        if 0x100 <= cp <= 0xFFFF:
            keep.add(cp)
    return keep


def get_glyph_u8g2(font_data: bytes, encoding: int) -> bytes | None:
    """Exact replica of LovyanGFX U8g2font::getGlyph(uint16_t encoding)."""
    pos = 23
    if encoding <= 255:
        if encoding >= ord("a"):
            pos += (font_data[19] << 8) | font_data[20]
        elif encoding >= ord("A"):
            pos += (font_data[17] << 8) | font_data[18]
        while font_data[pos + 1] != 0:
            if font_data[pos] == encoding:
                gsize = font_data[pos + 1]
                return font_data[pos + 2 : pos + gsize]
            pos += font_data[pos + 1]
        return None
    else:
        pos += (font_data[21] << 8) | font_data[22]
        lut_pos = pos
        while True:
            jump = (font_data[lut_pos] << 8) | font_data[lut_pos + 1]
            e = (font_data[lut_pos + 2] << 8) | font_data[lut_pos + 3]
            pos += jump
            lut_pos += 4
            if e >= encoding:
                break
        while True:
            e = (font_data[pos] << 8) | font_data[pos + 1]
            if e == 0:
                break
            gsize = font_data[pos + 2]
            if e == encoding:
                return font_data[pos + 3 : pos + gsize]
            pos += gsize
        return None


def subset_u8g2_font(src: bytes, keep_cps: set[int]) -> tuple[bytes, list[int]]:
    start_pos_unicode = (src[21] << 8) | src[22]
    prefix_end = 23 + start_pos_unicode
    prefix = src[:prefix_end]

    # Walk LUT to find start of actual Unicode glyph records
    lut_pos = prefix_end
    glyph_pos = prefix_end
    first_jump = (src[lut_pos] << 8) | src[lut_pos + 1]
    glyph_pos += first_jump

    kept_records = bytearray()
    kept_codes: list[int] = []
    pos = glyph_pos
    while pos + 2 < len(src):
        code = (src[pos] << 8) | src[pos + 1]
        if code == 0:
            break
        gsize = src[pos + 2]
        if gsize < 3 or pos + gsize > len(src):
            raise RuntimeError(f"Corrupt glyph at {pos}: code=0x{code:04X}, size={gsize}")
        if code in keep_cps:
            kept_records.extend(src[pos : pos + gsize])
            kept_codes.append(code)
        pos += gsize

    # Verify sorted ascending order
    if kept_codes != sorted(kept_codes):
        raise RuntimeError("Unicode glyphs in source font were not sorted ascending!")

    # Single LUT entry: jump=4 bytes (skip the 4-byte LUT itself), max_code=0xFFFF
    lut_entry = bytes([0x00, 0x04, 0xFF, 0xFF])
    terminator = bytes([0x00, 0x00])
    out = bytes(prefix) + lut_entry + bytes(kept_records) + terminator
    return out, kept_codes


def verify_subset(orig: bytes, sub: bytes, kept_codes: list[int]) -> None:
    # Verify all printable ASCII + degree sign
    for cp in list(range(0x20, 0x7F)) + [0xB0]:
        g_orig = get_glyph_u8g2(orig, cp)
        g_sub = get_glyph_u8g2(sub, cp)
        assert g_orig == g_sub, f"ASCII mismatch at 0x{cp:02X}"

    # Verify all kept Unicode codepoints
    for cp in kept_codes:
        g_orig = get_glyph_u8g2(orig, cp)
        g_sub = get_glyph_u8g2(sub, cp)
        assert g_orig is not None and g_orig == g_sub, f"Unicode mismatch at U+{cp:04X}"


def format_c_array(name: str, data: bytes) -> str:
    lines = [f"PROGMEM const uint8_t {name}[{len(data)}] = {{"]
    for i in range(0, len(data), 16):
        chunk = data[i : i + 16]
        lines.append("  " + ",".join(f"0x{b:02X}" for b in chunk) + ",")
    lines.append("};")
    return "\n".join(lines)


def main() -> None:
    c_text = open(EFONT_C, encoding="utf-8", errors="ignore").read()
    keep_cps = collect_keep_codepoints()
    print(f"Collected {len(keep_cps)} target Unicode codepoints")

    orig_16 = extract_font_bytes(c_text, "lgfx_efont_tw_16")
    orig_24 = extract_font_bytes(c_text, "lgfx_efont_tw_24_b")

    sub_16, kept_16 = subset_u8g2_font(orig_16, keep_cps)
    sub_24, kept_24 = subset_u8g2_font(orig_24, keep_cps)

    verify_subset(orig_16, sub_16, kept_16)
    verify_subset(orig_24, sub_24, kept_24)
    print(f"Self-test PASSED!")
    print(f"  efontTW_16  : {len(orig_16):>7} -> {len(sub_16):>6} bytes ({len(kept_16)} Unicode glyphs)")
    print(f"  efontTW_24_b: {len(orig_24):>7} -> {len(sub_24):>6} bytes ({len(kept_24)} Unicode glyphs)")

    with open(OUT_H, "w", encoding="utf-8") as f:
        f.write(
            "#pragma once\n"
            "#include <LovyanGFX.hpp>\n\n"
            "extern const lgfx::U8g2font snap_efontTW_16;\n"
            "extern const lgfx::U8g2font snap_efontTW_24_b;\n"
        )

    with open(OUT_CPP, "w", encoding="utf-8") as f:
        f.write(
            '#include "SubsetFonts.h"\n\n'
            + format_c_array("snap_efont_tw_16_data", sub_16)
            + "\n\n"
            + format_c_array("snap_efont_tw_24_b_data", sub_24)
            + "\n\n"
            + "const lgfx::U8g2font snap_efontTW_16 = { snap_efont_tw_16_data };\n"
            + "const lgfx::U8g2font snap_efontTW_24_b = { snap_efont_tw_24_b_data };\n"
        )

    print(f"Wrote {OUT_H} and {OUT_CPP}")


if __name__ == "__main__":
    main()
