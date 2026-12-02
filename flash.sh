#!/usr/bin/env bash
# Flash the cocot46plus (Pro Micro, Caterina bootloader) from macOS.
#
#   ./flash.sh            download the latest firmware from GitHub Releases
#   ./flash.sh FILE.hex   flash a local file instead
#
# Needs avrdude (brew install avrdude). When asked, press the reset button
# twice, or the Boot key on the adjust layer.
set -euo pipefail

repo="uzimith/qmk-cocot46plus"
name="aki27_cocot46plus_uzimith.hex"

command -v avrdude >/dev/null || { echo "avrdude がありません。先に brew install avrdude を実行してください。" >&2; exit 1; }

hex="${1:-}"
if [ -z "$hex" ]; then
    hex="$(mktemp -d)/$name"
    echo "最新のファームウェアをダウンロードしています..."
    curl -fsSL -o "$hex" "https://github.com/$repo/releases/download/latest/$name"
fi
[ -s "$hex" ] || { echo "$hex が見つかりません。" >&2; exit 1; }

# The keyboard has no serial port while running; one appears only while the
# bootloader waits (about 8 seconds). Watch for a port that was not there.
before="$(ls /dev/cu.usbmodem* 2>/dev/null || true)"
echo "リセットボタンを素早く 2 回押してください（Adjust レイヤーの Boot キーでも可）。60 秒待ちます。"
port=""
for _ in $(seq 600); do
    for p in /dev/cu.usbmodem*; do
        [ -e "$p" ] || continue
        if ! grep -qxF "$p" <<<"$before"; then
            port="$p"
            break 2
        fi
    done
    sleep 0.1
done
[ -n "$port" ] || { echo "ブートローダーが見つかりませんでした。もう一度実行してください。" >&2; exit 1; }

sleep 0.5
echo "$port に書き込みます..."
avrdude -p atmega32u4 -c avr109 -P "$port" -U "flash:w:$hex:i"
echo "完了しました。"
