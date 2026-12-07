#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
cc="${CC:-gcc}"
common=(-std=c11 -Wall -Wextra -Werror -Isrc)
cd "$root"
"$cc" --version
san=(-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-pie -no-pie)
export ASAN_OPTIONS=detect_leaks=1:halt_on_error=1
export UBSAN_OPTIONS=halt_on_error=1
"$cc" "${common[@]}" "${san[@]}" src/settings.c tests/test_settings.c -o "$tmp/settings"
"$cc" "${common[@]}" "${san[@]}" tests/test_ptt_status.c -o "$tmp/ptt"
"$cc" "${common[@]}" "${san[@]}" tests/test_display_controller.c -o "$tmp/display"
for name in settings ptt display; do
  "$tmp/$name"
done
for build in a b; do
  mkdir -p "$tmp/$build"
  cp -r src "$tmp/$build/"
  (
    cd "$tmp/$build"
    LC_ALL=C SOURCE_DATE_EPOCH=0 "$cc" "${common[@]}" -Os -g0 -c src/settings.c -o settings.o
    sha256sum settings.o > SHA256SUMS
  )
done
cmp "$tmp/a/settings.o" "$tmp/b/settings.o"
cmp "$tmp/a/SHA256SUMS" "$tmp/b/SHA256SUMS"
echo "Reproducibilidad local del objeto portable (mismo compilador):"
cat "$tmp/a/SHA256SUMS"
echo "Sin firmware ni validación RF."
