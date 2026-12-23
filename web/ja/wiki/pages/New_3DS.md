---
title: New 3DS
summary: Luma3DSを入れたNew 3DS、New 3DS LL、New 2DS LLで遊ぶCyberworld Endless。FBIがQRコードから入れるHOMEメニューのタイトルで、下画面はPET、3Dボリュームで奥行きが出て、オンラインはネットバトル以外に対応。
categories: Systems
sources: docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/GUIDE.md, 3ds/README.md, docs/code/platforms.md, docs/engine/updates.md, CHANGELOG.md
redirects: 3DS, Nintendo_3DS
image: shots/minimap-second.png
caption: ネットでの2画面。上がゲーム、下がレイヤーのマップ
infobox:
  種類: 携帯ゲーム機
  ファイル: `cyberworld-endless.cia`（HOMEメニュー）か`cyberworld-endless.3dsx`（Homebrew Launcher）
  必要なもの: Luma3DSを入れたNew 3DS、New 3DS LL、New 2DS LL。CIAにはFBI
  ROM: `sdmc:/3ds/cyberworld-endless/rom/`、または`sdmc:/roms/gba/`、`sdmc:/roms/nds/`、`sdmc:/roms/`、`sdmc:/gba/`、`sdmc:/nds/`
  セーブ: `sdmc:/3ds/cyberworld-endless/`
  オンライン: [[NetBattles|ネットバトル]]以外
  アップデート: `.3dsx`は自分で入れる。CIAはQRコードを出す
  対応開始: {{v|0.4.0}}
---
**New 3DS**版のCyberworld Endlessは、カスタムファームウェア（Luma3DS）を入れたNew 3DS、New 3DS LL、New 2DS LLで、HOMEメニューのタイトルとして、またはHomebrew Launcherから動きます。ゲームは上画面に映り、下画面はその横のPETです。旧型の3DSと2DSでは遅すぎて動きません。

## インストール

HOMEメニューに入れるには：

1. **FBI**を開き、**Remote Install**、**Scan QR Code**の順に選びます。
2. [ダウンロードページの3DSの項目](site:download/#3ds)にあるコードを読み取ります。FBIが最新リリースの`cyberworld-endless.cia`をダウンロードして、アイコンとバナーつきでインストールします。

CIAをSDカードにコピーして、FBIのSDブラウザから入れることもできます。削除はFBIのTitlesの一覧から。

Homebrew Launcherで使うなら、`cyberworld-endless.3dsx`を`sdmc:/3ds/`にコピーして、そこから起動します。同じゲームで、セーブも共通です。

## ROMとセーブ

3本のROMは`sdmc:/3ds/cyberworld-endless/rom/`に置くか、3DSでGBAやDSのゲームをよく置く場所（`sdmc:/roms/gba/`、`sdmc:/roms/nds/`、`sdmc:/roms/`、`sdmc:/gba/`、`sdmc:/nds/`）にそのまま置いておきます。ファイル名は何でもかまいません。[[Battle_Network_5|エグゼ5 DS]]と[[Battle_Network_4|エグゼ4]]のROMは、エグゼ6と別のフォルダにあってもかまいません。ゲームが3本を読んで確かめるので、起動に数秒かかります。

[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`log.txt`は`sdmc:/3ds/cyberworld-endless/`にあります。

## この機種でのちがい

**2つの画面。** 下画面は、エグゼ6のPETの画面と同じ枠のPETで、HP、ゼニー、バグのかけらが出ます。ネットではレイヤーのマップを開いたまま、フォルダ編集ではフォルダ全体、バトルではカスタム画面のカーソルのチップと戦いのようす、ナビカスタマイザーではカーソルのプログラムとRUNの結果を映します。すべてのパネルは[[Second_screen]]にあります。

**画面。** 上画面の高さいっぱいに1.5倍で映り、ピクセルのふちは少しなじませてあります。オプションの[[Display]]のページの**Scale**で変えられます：**Integer**はまん中に等倍でくっきり、**Stretch**は上画面の横幅いっぱい。

**立体視。** 3Dボリュームを上げると、ネットが画面の奥に沈みます。背景は遠く、床は奥へ傾き、ロックマンとウイルスはそれぞれの奥行きに立ち、HUDとメッセージは画面の表面に。Displayの**3D depth**の行で、最初からオンです。オフにすると、3Dボリュームは何もしません。Smooth motionとLCD 3xは3DSにはありません。

**速さ。** ゲームはフルスピード、毎秒60フレームで動きます。最初のNEW GAMEでは、エグゼ6を一度起動するため、約15秒画面が黒くなります。新しいランの最初のレイヤーは、作るのに約20秒かかります（「Building the net...」）。CONTINUEも同じです。

**操作。** 3DSのボタンがGBAのボタンで、十字ボタンかスライドパッドで動きます。HOMEボタンは、ほかのゲームと同じように中断します。

**オンライン。** [[Net_Square|ネットスクエア]]、トレード、今週の[[DeepNet|ディープネット]]は、ほかの機種と同じです。ネットバトルへの参加と観戦はできません。ネットバトルで2台分のGBAを動かすと1フレームに約26ミリ秒かかり、1フレームの時間の1.5倍になるためです。チャンネルのバトルの実況は届きます。

## メモ

- **アップデート。** `.3dsx`は自分でアップデートします。新しいファイルを横にダウンロードし、ゲームが終了して古いファイルと入れかえ、Homebrew Launcherに戻るので、そこからまた起動します。CIAは、リリースのページをQRコードで出します。スマホのカメラで読むと、新しいCIAがあります（[[Updates]]）。
- 旧型の3DSと2DSには対応していません。GBAのコアだけで1フレームより長くかかります。
- HOMEメニューのバナーでは、今のトレーラーの音楽が数秒流れます。

## 歴史

- {{v|0.4.0}}：最初の3DS版。`.3dsx`とCIA、ダウンロードページのQRコード。
- {{v|0.10.0}}：下画面がPETに。
- {{v|0.12.0}}：3DSでもエグゼ5のROMを読む。
- {{v|0.13.0}}：ネットスクエア（ネットバトルなし）。
- {{v|0.20.0}}：エグゼ4のROM。追加のROMは2つのうち1つだけ。
- {{v|0.22.0}}：フルスピードの立体視。`.3dsx`が自分でアップデート。
- {{v|0.24.1}}：エグゼ5とエグゼ4のROMを両方読む。
- {{v|0.27.0}}：バトルに遠近感がつき、下画面のマップが立体に。レイヤーの生成も高速化。
- {{v|0.28.0}}：3Dバトルの敵とHP表示の奥行き、グリッチレイヤーの処理落ちを修正。

## ギャラリー

![バトル。上にカスタム画面、下にカーソルのチップ](shots/second-battle.png)
![上にフォルダ編集、下にフォルダ全体](shots/second-folder.png)
![上にナビカスタマイザー、下にカーソルのプログラム](shots/second-navicust.png)
![エグゼ5とエグゼ4のROMが見つかったタイトル](shots/3ds-both-roms.png)
