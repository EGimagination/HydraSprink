#!/usr/bin/env python3
"""Compresses html.h into html_gz.h, which saves about 80 KB of flash.

Run it after editing html.h:   python3 tools/pack_html.py
If you forget, nothing breaks: the sketch notices the two don't match and
sends the uncompressed page, at the cost of a bigger build.
"""
import gzip, pathlib

root = pathlib.Path(__file__).resolve().parent.parent
src = (root / "html.h").read_bytes().replace(b"\r\n", b"\n")
start = src.index(b'R"HTMLRAW(') + len(b'R"HTMLRAW(')
page = src[start:src.index(b')HTMLRAW"', start)]
icon = (root / "tools" / "icon.png").read_bytes()

h = 2166136261
for b in page:
    h = ((h ^ b) * 16777619) & 0xFFFFFFFF


def array(name, data):
    rows = [",".join(str(b) for b in data[i:i + 32]) for i in range(0, len(data), 32)]
    return "const uint8_t %s[] PROGMEM = {\n%s\n};\n" % (name, ",\n".join(rows))


gz = gzip.compress(page.strip(b"\n") + b"\n", 9, mtime=0)
(root / "html_gz.h").write_text(
    "// Made by tools/pack_html.py from html.h. Do not edit.\n#pragma once\n#include <Arduino.h>\n"
    "#define HTML_SRC_LEN  %du\n#define HTML_SRC_HASH 0x%08Xu\n" % (len(page), h)
    + array("INDEX_GZ", gz) + array("ICON_PNG", icon))
print("html.h %d bytes -> %d compressed, icon %d" % (len(page), len(gz), len(icon)))
