src = r"C:\POC-LINK_V2\RSC1_ICOM\android\app\src\main\assets\index.html"
dst = r"C:\POC-LINK_V2\RSC1_ICOM\firmware\arduino\POC_LINK_V2\index_html.h"

with open(src, "r", encoding="utf-8") as f:
    html = f.read()

hdr = (
    "#ifndef INDEX_HTML_H\n"
    "#define INDEX_HTML_H\n\n"
    "#include <pgmspace.h>\n\n"
    'const char INDEX_HTML[] PROGMEM = R"rawliteral('
    + html
    + ')rawliteral";\n\n#endif\n'
)

with open(dst, "w", encoding="utf-8") as f:
    f.write(hdr)

assert "settings-local-group" in hdr, "Missing settings-local-group!"
assert "decodeAdpcm8kPacket" in hdr, "Missing decodeAdpcm8kPacket!"
print(f"Synced index_html.h OK: {len(hdr)} chars")
