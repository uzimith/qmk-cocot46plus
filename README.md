# qmk-cocot46plus

[cocot46plus](https://github.com/aki27kbd/cocot46plus) 用の QMK キーマップ（[QMK External Userspace](https://docs.qmk.fm/newbs_external_userspace) 形式）。

cocot46plus は QMK 本家に収録されていないため、設計者のフォーク [aki27kbd/qmk_firmware](https://github.com/aki27kbd/qmk_firmware) に対してビルドします。

## キーマップ

`uzimith`（Pro Micro / ATmega32U4 用、出力は `.hex`）。
[uzimith/zmk-keyboard-cornix](https://github.com/uzimith/zmk-keyboard-cornix) の `config/cornix.keymap` を移植したものです。

Remap / VIA には対応していません。キーマップを変えるときは `keyboards/aki27/cocot46plus/keymaps/uzimith/keymap.c` を直してビルドし直してください（8 レイヤーを Pro Micro の EEPROM に保存できないため外しています）。

![キーマップ](keymap-drawer/cocot46plus.svg)

図の見方: キー下段の小さい文字は長押し時の動作、青いラベルは 2 キー同時押しのコンボ、赤いキーはそのレイヤーに入るために押しているキーです。空白のキーは「下のレイヤーと同じ」か「無効」です。図は `keymap-drawer/cocot46plus.yaml` から [keymap-drawer](https://github.com/caksoylar/keymap-drawer) で生成しています（`keymap draw keymap-drawer/cocot46plus.yaml -o keymap-drawer/cocot46plus.svg`）。キーマップを変えたら YAML も手で直してください。

| レイヤー | 入り方 |
|---|---|
| Base | — |
| Win | Adjust レイヤーの `C` の位置でトグル。左親指の GUI が CTRL になり、CTRL+TAB でアプリ切り替え |
| Symbol | Space 長押し（左右） |
| Num | 左右の親指のいちばん内側のキー長押し |
| Function | Symbol + Num |
| Adjust | Symbol + Navi（Space と、その隣の英数またはかなを同時に長押し） |
| Navi | 左親指 LANG2（英数）長押し / 右親指 LANG1（かな）長押し / `.` 長押し |
| Mouse | トラックボールを動かすと自動で入り、止めてしばらくすると戻る（オートマウスレイヤー） |

Cornix との違い:

- 最下段は片側 4 キーなので、外側の Alt と Adjust キーはありません。Alt はホームロウ（`S` / `L`）を使います。
- Adjust レイヤーの Bluetooth 関連キーは、ブートローダー・RGB・トラックボール設定に置き換えています。
- ホームロウ Mod の「反対の手のキーでだけホールドになる」判定は、このフォークの QMK にはないため再現していません。
- Symbol（Space 長押し）と Num レイヤーの間、トラックボールはスクロールになります。
- Mouse レイヤーは左右対称で、`D` / `K` が右クリック、`F` / `J` が左クリック、`X` / `.` が中クリック、`C` / `,` がマウスの戻る、`V` / `M` が進む（ボタン 4 / 5）です。それ以外のキーは Base のままです。Mod（Cmd・Shift など）を押しているときは、左右クリック以外のキーで Mouse レイヤーが外れるので、ボールを動かした直後でも Cmd+C / V / X などがそのまま使えます。Cmd+クリックは、親指の Cmd を押しながら `F` / `J` か親指のクリックボタンです。
- Navi レイヤーは左右とも矢印（`A` `S` `D` `F` / `H` `J` `K` `L`）で、その下の段（`X` `C` / `M` `,`）が PageDown / PageUp です。
- `D`+`F` または `J`+`K` を同時に押している間、トラックボールはすぐにスクロールになります（Base と Mouse）。
- エンコーダーは回転で縦スクロール、押し込みでミュートです。

## ビルド

### GitHub Actions

push すると `.github/workflows/build_binaries.yaml` がビルドし、Releases の `latest` に `.hex` を公開します。

### 書き込み（macOS）

`flash.sh` が最新の `.hex` を Releases からダウンロードし、ブートローダーに入ったのを待って avrdude で書き込みます。

```bash
brew install avrdude
```

```bash
./flash.sh
```

「リセットボタンを素早く 2 回押してください」と出たら、リセットボタンを 2 回押すか、Adjust レイヤーの Boot キーを押します。手元の `.hex` を書き込むときは `./flash.sh ファイル名.hex` です。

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
