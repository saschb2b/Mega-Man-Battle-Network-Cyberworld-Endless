---
title: PSP
summary: カスタムファームウェアを入れたPSP-2000以降で遊ぶCyberworld Endless。3本のROMを使い、gpSPでオフラインで遊ぶ。
categories: Systems
sources: docs/GUIDE.md, psp/README.md, docs/code/platforms.md, docs/engine/emulation/psp-and-ds.md, docs/engine/updates.md
redirects: PlayStation_Portable
image: shots/psp-title.png
caption: PSPの480x272でのタイトル
infobox:
  種類: 携帯ゲーム機
  ファイル: `cyberworld-endless-psp.zip`
  必要なもの: カスタムファームウェア（6.61 PROかARK-4）を入れたPSP-2000、PSP-3000、PSP go、PSP Street
  ROM: `PSP/GAME/cyberworld-endless/rom/`、または`ms0:/ROMS/GBA`、`ms0:/ROMS`、`ms0:/PSP/GAME/gpSP`
  セーブ: EBOOTの横（`PSP/GAME/cyberworld-endless/`）
  オンライン: なし
  アップデート: 手動：新しいzipを古いフォルダに上書き
  対応開始: {{v|0.22.0}}
---
**PSP**版のCyberworld Endlessは、カスタムファームウェア（6.61 PROかARK-4）を入れたPSP-2000、PSP-3000、PSP go、PSP Streetで動きます。ほかの機種と同じ3本の[[ROMs|ROM]]が必要です。GBAコアはgpSPで、オフライン専用です。

## インストール

1. [ダウンロードページ](site:download/)の`cyberworld-endless-psp.zip`を、メモリースティックのルートに展開します。ゲームは`PSP/GAME/cyberworld-endless/`に入ります（PSP goの本体メモリでは`ef0:/PSP/GAME/`）。
2. エグゼ6 グレイガ、エグゼ5 DS、エグゼ4（レッドサン または ブルームーン）の3本のROMを`PSP/GAME/cyberworld-endless/rom/`に置きます。
3. XMBの「ゲーム」、「メモリースティック」から起動します。

## ROMとセーブ

ROMは、PSPでGBAのゲームをよく置く場所（`ms0:/ROMS/GBA`、`ms0:/ROMS`、`ms0:/PSP/GAME/gpSP`）にそのまま置いてもかまいません。ファイル名も何でもかまいません。

[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`log.txt`はEBOOTの横にあります。

## この機種でのちがい

![PSPでのレイヤー](shots/psp-layer.png)

**オフライン。** オンラインの機能はありません：[[Net_Square|ネットスクエア]]、[[NetBattles|ネットバトル]]、トレード、[[DeepNet|ディープネット]]、クラウドセーブ。セーブをファイルでほかの機種とやりとりすることはできます（[[Saves]]）。

**PSPにないもの：** [[Anonymous_statistics|匿名の統計]]（たずねません）、[[Second_screen|2画面目]]、振動、Depth lighting。

**画面。** PSPの480x272の画面には、GBAの240x160が整数倍では等倍でしか入りません。そのためゲームは、画面いっぱいになめらかに広げて映します。

**操作。** ×ボタンがGBAのA、○ボタンがBです。LとR、STARTとSELECT、方向キーかアナログパッド。オプションの[[Controls]]で変えられます。

HOMEボタンの「ゲームを終了」は、その場で終了します。ランは最後のチェックポイント（レイヤーの始まり、ガーディアンのアリーナの入口）から続きます。

## メモ

- **別のコア。** mGBAのインタプリタは、PSPの1フレーム16.7ミリ秒のうち19〜25ミリ秒かかります。PSPのCPU向けに書かれたgpSPのダイナレックなら約7ミリ秒です。そこでPSP版は、エグゼ6をgpSPで動かします。gpSPはGPL-2.0なので、このビルドはGPLでの配布になります。zipにはライセンスと、ソースの場所を書いた`SOURCE.txt`が入っています。
- **アップデート。** PSPは新しいバージョンを確かめません。新しいリリースのzipを古いフォルダに上書きで展開します。EBOOTの横のセーブは残ります。
- PSP-1000はメモリが32MBで、ゲームに必要な64MBに足りないため、対応していません。
- このビルドはPPSSPPで遊んだもので、実機ではまだ動かしていません。報告を歓迎します（[[Reporting_bugs]]）。

## 歴史

- {{v|0.22.0}}：最初のPSP版。
- {{v|0.30.0}}：3本そろっても本体のメモリに収まる。新しいエリアは約12秒で開き、CONTINUEでゲームが終了することもなくなった。ボタンの案内も、OptionsとShareではなく本体どおりStartとSelectに。
