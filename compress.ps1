
cd "C:\Users\Techo\Downloads\awdordc-decomp"

# Compress report.json using gzip
@'
import gzip
from pathlib import Path

src = Path("build/yw2e/report.json")
dst = Path("build/yw2e/report.json.gz")

with src.open("rb") as f, gzip.open(dst, "wb", compresslevel=9) as g:
    while chunk := f.read(1024 * 1024):
        g.write(chunk)

print("Original size:", src.stat().st_size, "bytes")
print("Compressed size:", dst.stat().st_size, "bytes")
print("Saved to:", dst)
'@ | python -
