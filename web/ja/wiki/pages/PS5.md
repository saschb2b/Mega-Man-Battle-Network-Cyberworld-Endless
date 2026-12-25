---
title: PS5
summary: ジェイルブレイクしたPS5で遊ぶCyberworld Endless。Prospero Storeから入れるか、フォルダを/data/homebrew/にコピーするネイティブアプリで、ネットバトルをふくむオンラインに対応。
categories: Systems
sources: docs/GUIDE.md, ps5/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: PlayStation_5
image: shots/download-ps5.png
caption: ダウンロードページのPS5の項目
infobox:
  種類: 据え置き機
  ファイル: `cyberworld-endless-ps5.zip`、またはProspero Storeから
  必要なもの: ジェイルブレイクしたPS5とShadowMountPlus
  ROM: `/data/cyberworld-endless/rom/`、またはUSBドライブ（`roms/gba/`、`roms/nds/`、`gba/`、`nds/`、いちばん上）
  セーブ: `/data/cyberworld-endless/`
  オンライン: すべて
  アップデート: 新しいバージョンが載るProspero Storeを案内
  対応開始: {{v|0.18.0}}
---
**PS5**版のCyberworld Endlessは、ジェイルブレイクしたPS5向けのネイティブアプリです。アプリのフォルダ`CWEN00001/`を、Prospero Storeがインストールするか、手でコピーします。etaHENでPS4のパッケージを入れられるPS5なら、[[PS4]]版のパッケージも使えます。

## インストール

PS5の自作ソフトのストア、Prospero Storeからなら、そこで**Cyberworld Endless**をインストールします。

手で入れるなら：

1. [ダウンロードページ](site:download/)の`cyberworld-endless-ps5.zip`を展開します。
2. 中の`CWEN00001/`フォルダを、FTPで`/data/homebrew/`にコピーします。ShadowMountPlusがタイトルとして登録します。
3. 3本のROMを`/data/cyberworld-endless/rom/`に置きます。
4. タイルから起動します。

## ROMとセーブ

ROMの場所はPS4と同じです：`/data/cyberworld-endless/rom/`か、USBドライブの`roms/gba/`と`roms/nds/`、`gba/`と`nds/`、いちばん上。ファイル名は何でもかまいません。[[Battle_Network_5|エグゼ5 DS]]と[[Battle_Network_4|エグゼ4]]のROMは、エグゼ6と別のフォルダにあってもかまいません。

[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`log.txt`は`/data/cyberworld-endless/`にあります。アプリのフォルダの外なので、アップデートしても残ります。PS4版のセーブも同じ場所です。

## この機種でのちがい

×ボタンがGBAのA、○ボタンがBです。タッチパッドを押すとSELECT、つまりエグゼ6のマップです。クリエイトボタンはPS5自身のもので、スクリーンショットに使われます。残りはオプションの[[Controls]]で変えられます。

オンラインはほかの機種と同じです：[[Lan's_HP|熱斗のHP]]のゲート、[[Net_Square|ネットスクエア]]、[[NetBattles|ネットバトル]]、トレード、[[DeepNet|ディープネット]]。[[Anonymous_statistics|匿名の統計]]についても、ほかの機種と同じようにたずねます。

## メモ

- **アップデート。** 新しいバージョンが出るとタイトルが知らせます。オプションの行は、リリースに合わせて更新されるProspero Storeと、リリースページを案内します。手でフォルダを上書きしても、セーブは残ります（[[Updates]]）。
- PS5に入れるには、自作ソフトとして入れるしかありません。ほかのゲームのROMを動かして書きかえるゲームは、署名つきのタイトルにはなれません。

## 歴史

- {{v|0.18.0}}：最初のPS5版。
- {{v|0.18.1}}：0.18.0では起動を断られていたアプリが起動し、オンラインにもつながるように。
- {{v|0.30.0}}：LCD 3xとDepth lightingでも速度が落ちない。
