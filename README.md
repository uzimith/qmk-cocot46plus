# qmk-cocot46plus

[cocot46plus](https://github.com/aki27kbd/cocot46plus) 用の QMK キーマップ（[QMK External Userspace](https://docs.qmk.fm/newbs_external_userspace) 形式）。

cocot46plus は QMK 本家に収録されていないため、設計者のフォーク [aki27kbd/qmk_firmware](https://github.com/aki27kbd/qmk_firmware) に対してビルドします。

## キーマップ

| キーマップ | 対象マイコン | 出力 | 元にした公式キーマップ |
|---|---|---|---|
| `uzimith` | Pro Micro (ATmega32U4) | `.hex` | `default` |
| `uzimith_rp2040` | RP2040 版 Pro Micro 互換ボード | `.uf2` | `rp2040`（オートクリックレイヤー付き） |

どちらも VIA 有効なので、書き込み後は [Remap](https://remap-keys.app/configure) / VIA からキーマップを変更できます。
使わない方は `qmk.json` の `build_targets` とディレクトリから削除してください。

## ビルド

### GitHub Actions

push すると `.github/workflows/build_binaries.yaml` がビルドし、Releases の `latest` にファームウェアを公開します。

### ローカル

```bash
git clone --recurse-submodules https://github.com/aki27kbd/qmk_firmware.git
```

```bash
qmk config user.qmk_home=/path/to/qmk_firmware
```

```bash
qmk config user.overlay_dir=/path/to/qmk-cocot46plus
```

```bash
qmk userspace-compile
```

## 独自キーコード

| キーコード | 動作 |
|---|---|
| `CPI_SW` | CPI 切り替え |
| `SCRL_SW` | スクロール速度切り替え |
| `ROT_R15` / `ROT_L15` | センサー座標を 15° 回転 |
| `SCRL_MO` | 押している間スクロールモード |
| `SCRL_TO` | スクロールモードのトグル |
| `SCRL_IN` | スクロール方向反転 |
