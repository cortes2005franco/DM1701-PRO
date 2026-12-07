#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/corpus"
python3 - "$tmp/corpus" <<'PY'
import pathlib, struct, sys, zlib
p = pathlib.Path(sys.argv[1])
s = b"DMPR" + bytes([1,50,15,1,0,0,0,0])
d = b"DSP" + bytes([1,50,20,15,0])
(p/"settings").write_bytes(s + struct.pack("<I", zlib.crc32(s)))
(p/"display").write_bytes(d + struct.pack("<I", zlib.crc32(d)))
(p/"zero").write_bytes(bytes(16))
(p/"short").write_bytes(b"D")
PY
clang -std=c11 -Wall -Wextra -Werror -O1 -g -Isrc -fsanitize=fuzzer,address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer src/settings.c host/fuzz_preferences.c -o "$tmp/fuzz"
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 "$tmp/fuzz" -runs=100000 -seed=1701 -max_len=32 -timeout=5 "$tmp/corpus"
