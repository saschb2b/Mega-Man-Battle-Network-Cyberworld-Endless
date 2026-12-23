---
title: PS4
summary: GoldHENを入れたPS4で遊ぶCyberworld Endless。Package Installerで入れるパッケージで、ROMは本体のドライブかUSBドライブに置き、ネットバトルをふくむオンラインに対応。
categories: Systems
sources: docs/GUIDE.md, ps4/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: PlayStation_4
image: shots/download-ps4.png
caption: ダウンロードページのPS4の項目
infobox:
  種類: 据え置き機
  ファイル: `cyberworld-endless.pkg`
  必要なもの: GoldHENを入れたPS4
  ROM: `/data/cyberworld-endless/rom/`、またはUSBドライブ（`roms/gba/`、`roms/nds/`、`gba/`、`nds/`、いちばん上）
  セーブ: `/data/cyberworld-endless/`
  オンライン: すべて
  アップデート: 手動：新しいパッケージ
  対応開始: {{v|0.18.0}}
---
**PS4**版のCyberworld Endlessは、GoldHENを入れたPS4向けのパッケージです。GoldHENのPackage Installerでインストールすると、ホーム画面にタイルが付きます。PS4のパッケージを入れられる（etaHENの）[[PS5]]でも同じファイルが使えますが、PS5には専用のビルドがあります。

## インストール

1. [ダウンロードページ](site:download/)の`cyberworld-endless.pkg`をUSBドライブにコピーするか、ネットワークで送ります。
2. GoldHENのPackage Installerでインストールします（PS5ではetaHENのもので）。
3. 3本のROMを本体のドライブの`/data/cyberworld-endless/rom/`に置きます。GoldHENのFTPで届きます。
4. ホーム画面のタイルから起動します。

## ROMとセーブ

ROMはUSBドライブに置いたままでもかまいません：`roms/gba/`と`roms/nds/`、`gba/`と`nds/`、またはドライブのいちばん上（`/mnt/usb0/`）。ファイル名も何でもかまいません。[[Battle_Network_5|エグゼ5 DS]]と[[Battle_Network_4|エグゼ4]]のROMは、エグゼ6と別のフォルダにあってもかまいません。

[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`log.txt`は`/data/cyberworld-endless/`にあります。

## この機種でのちがい

×ボタンがGBAのA、○ボタンがBです。L1とR1、OPTIONSがSTART、方向キーか左スティック。オプションの[[Controls]]で変えられ、SELECTもそこで決めます。

ホーム画面からゲームを閉じると、その場で終了します。ランは最後のチェックポイントから続きます。

オンラインはほかの機種と同じです：[[Lan's_HP|熱斗のHP]]のゲート、[[Net_Square|ネットスクエア]]、[[NetBattles|ネットバトル]]、トレード、[[DeepNet|ディープネット]]。このビルドは[[Anonymous_statistics|匿名の統計]]を送らず、たずねもしません。

## メモ

- **アップデート。** PS4版は新しいバージョンを確かめません。確かめる手段がないためです。新しいリリースのパッケージを上から入れます。`/data/cyberworld-endless/`のセーブは残ります（[[Updates]]）。
- PS4に入れるには、自作ソフトとして入れるしかありません。ほかのゲームのROMを動かして書きかえるゲームは、署名つきのタイトルにはなれません。

## 歴史

- {{v|0.18.0}}：最初のPS4版。
