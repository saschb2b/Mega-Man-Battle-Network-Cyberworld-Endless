---
title: Nintendo Switch
summary: Atmosphèreを入れたSwitchで遊ぶCyberworld Endless。Homebrew Menuから起動する.nroで、ネットバトルをふくむオンラインに対応し、自分でアップデートする。
categories: Systems
sources: docs/GUIDE.md, switch/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: Switch
image: shots/download-switch.png
caption: ダウンロードページのSwitchの項目
infobox:
  種類: 携帯ゲーム機、据え置き機
  ファイル: `cyberworld-endless.nro`
  必要なもの: カスタムファームウェア（Atmosphère）
  ROM: `sdmc:/switch/cyberworld-endless/rom/`、または`sdmc:/roms/gba/`、`sdmc:/roms/nds/`、`sdmc:/roms/`、`sdmc:/gba/`、`sdmc:/nds/`
  セーブ: `sdmc:/switch/cyberworld-endless/`
  オンライン: すべて
  アップデート: 自分で入れる
  対応開始: {{v|0.18.0}}
---
**Nintendo Switch**版のCyberworld Endlessは、カスタムファームウェア（Atmosphère）を入れたSwitchのHomebrew Menu向けの`.nro`です。ほかの機種と同じゲームで、[[NetBattles|ネットバトル]]をふくむオンラインに対応しています。

## インストール

1. [ダウンロードページ](site:download/)の`cyberworld-endless.nro`を、SDカードの`sdmc:/switch/cyberworld-endless/`にコピーします。
2. 3本のROMを`sdmc:/switch/cyberworld-endless/rom/`に置きます。
3. ゲームを起動するときにRを押したままにしてHomebrew Menuを開き、**Cyberworld Endless**を起動します。

この開き方なら、ゲームはタイトル1本分のメモリを全部使えます。アルバムから開いたHomebrew Menuではアプレットとして動き、メモリが少なくなります。どちらで動いていて、メモリがどれだけあったかは、`log.txt`の最初の行に出ます。

## ROMとセーブ

ROMは、SwitchでGBAやDSのゲームをよく置く場所（`sdmc:/roms/gba/`、`sdmc:/roms/nds/`、`sdmc:/roms/`、`sdmc:/gba/`、`sdmc:/nds/`）にそのまま置いてもかまいません。ファイル名も何でもかまいません。[[Battle_Network_5|エグゼ5 DS]]と[[Battle_Network_4|エグゼ4]]のROMは、エグゼ6と別のフォルダにあってもかまいません。

[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`log.txt`は`sdmc:/switch/cyberworld-endless/`にあります。

## この機種でのちがい

GBAのボタンは、Switchの同じ名前のボタンです：A、B、L、R。＋がSTART、－がSELECTで、方向ボタンかLスティックで動きます。オプションの[[Controls]]で変えられます。

HOMEボタンで、ほかの自作ソフトと同じように閉じます。ランは、ロックマンが立っている場所のまま残ります。

オンラインは本体のWi-Fiで：[[Lan's_HP|熱斗のHP]]のゲート、[[Net_Square|ネットスクエア]]、ネットバトル、トレード、[[DeepNet|ディープネット]]。

## メモ

- **アップデート。** **Update now**が新しい`.nro`を古いものの横にダウンロードします。ゲームが終了して古いファイルと入れかえ、Homebrew Menuがまた起動します。セーブはそのままです（[[Updates]]）。
- Switchに入れるには、自作ソフトとして入れるしかありません。ほかのゲームのROMを動かして書きかえるゲームは、署名つきのタイトルにはなれません。

## 歴史

- {{v|0.18.0}}：最初のSwitch版。
- {{v|0.21.2}}：ランの開始でクラッシュする不具合を修正。
- {{v|0.22.0}}：`.nro`が自分でアップデート。
