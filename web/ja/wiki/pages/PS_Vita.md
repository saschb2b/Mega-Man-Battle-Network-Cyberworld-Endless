---
title: PS Vita
summary: HENkakuかh-encoreを入れたPlayStation VitaやPlayStation TVで遊ぶCyberworld Endless。VitaShellで入れる.vpkで、ホーム画面にアイコンが付き、ネットバトルをふくむオンラインに対応。
categories: Systems
sources: docs/GUIDE.md, vita/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: Vita, PlayStation_Vita
image: shots/download-vita.png
caption: ダウンロードページのPS Vitaの項目
infobox:
  種類: 携帯ゲーム機
  ファイル: `cyberworld-endless.vpk`
  必要なもの: カスタムファームウェア（HENkakuかh-encore）とVitaShell
  ROM: `ux0:data/cyberworld-endless/rom/`、または`ux0:roms/gba/`、`ux0:roms/nds/`、`ux0:roms/`、`ux0:data/gba/`
  セーブ: `ux0:data/cyberworld-endless/`
  オンライン: すべて
  アップデート: リリースへのQRコードを出す
  対応開始: {{v|0.18.0}}
---
**PS Vita**版のCyberworld Endlessは、カスタムファームウェア（HENkakuかh-encore）を入れたPlayStation VitaとPlayStation TV向けの`.vpk`です。VitaShellでインストールすると、ホーム画面にアイコンとLiveAreaが付きます。

## インストール

1. [ダウンロードページ](site:download/)の`cyberworld-endless.vpk`をメモリーカードにコピーします。
2. VitaShellでインストールします（ファイルの上で×ボタン）。
3. 3本のROMを`ux0:data/cyberworld-endless/rom/`に置きます。
4. ホーム画面のアイコンから起動します。

## ROMとセーブ

ROMは、VitaでGBAやDSのゲームをよく置く場所（`ux0:roms/gba/`、`ux0:roms/nds/`、`ux0:roms/`、`ux0:data/gba/`）にそのまま置いてもかまいません。ファイル名も何でもかまいません。[[Battle_Network_5|エグゼ5 DS]]と[[Battle_Network_4|エグゼ4]]のROMは、エグゼ6と別のフォルダにあってもかまいません。

[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`log.txt`は`ux0:data/cyberworld-endless/`にあります。

## この機種でのちがい

×ボタンがGBAのA、○ボタンがBです。LとR、STARTとSELECT、方向キーか左スティック。オプションの[[Controls]]で変えられます。前面のタッチ画面にさわると、スマホと同じタッチ操作が出ます。

LiveAreaからゲームを閉じると、Vitaのどのゲームとも同じく、その場で終了します。ランは、ロックマンが立っていた場所からではなく、最後のチェックポイント（レイヤーの始まり、ガーディアンのアリーナの入口）から続きます。

Depth lightingはVitaにはありません（[[Display]]）。Vitaには振動のモーターもありません。

オンラインはVitaのWi-Fiで：[[Lan's_HP|熱斗のHP]]のゲート、[[Net_Square|ネットスクエア]]、[[NetBattles|ネットバトル]]、トレード、[[DeepNet|ディープネット]]。

## メモ

- **アップデート。** 新しいバージョンが出るとタイトルが知らせ、アップデートの箱の**QR code**がリリースのページをコードで出します。スマホのカメラで読めます。新しいVPKをVitaShellで上から入れれば、セーブは残ります（[[Updates]]）。
- Vitaに入れるには、自作ソフトとして入れるしかありません。ほかのゲームのROMを動かして書きかえるゲームは、署名つきのタイトルにはなれません。

## 歴史

- {{v|0.18.0}}：最初のPS Vita版。
- {{v|0.24.1}}：0.24.0からVitaで遅くなっていたのを修正。
