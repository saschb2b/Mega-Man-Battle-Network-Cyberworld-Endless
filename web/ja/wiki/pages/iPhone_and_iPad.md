---
title: iPhone・iPad
summary: iOS 14以降のiPhone・iPadで遊ぶCyberworld Endless。SideStoreかAltStore Classicから自分のApple IDで入れ、ROMは「ファイル」で選ぶ。
categories: Systems
sources: docs/GUIDE.md, ios/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: iOS, iPhone, iPad
image: shots/phone-upright.png
caption: 縦持ちのスマホ。画面の下にゲームのタッチ操作
infobox:
  種類: スマホ、タブレット
  ファイル: SideStoreかAltStore Classicのソース`altstore-source.json`、または`cyberworld-endless.ipa`
  必要なもの: iOS 14以降。SideStoreかAltStore Classic（最初にパソコンで設定）
  ROM: [[ROMs_screen|ROMの画面]]から「ファイル」で選んだフォルダ、または**このiPhone内 › Cyberworld**
  セーブ: **このiPhone内 › Cyberworld**。コピー`cyberworld-endless.cwsave`はROMのフォルダ
  オンライン: すべて
  アップデート: SideStoreかAltStoreから
  対応開始: {{v|0.7.0}}
---
**iPhone・iPad**版のCyberworld Endlessは、iOS 14以降、iPhone 6s以降のすべてのiPhoneと第5世代以降のすべてのiPadで動きます。AppleのApp Storeには、ROMで動くゲームの居場所がありません。そこで、SideStoreかAltStore Classicから、プレイヤー自身のApple IDでインストールします。

## インストール

1. [SideStore](https://sidestore.io)を一度だけ、パソコンを使って設定します。[iloader](https://iloader.app)（Windows、macOS、Linux）がUSBケーブルでSideStoreを入れ、iPhone側のLocalDevVPNアプリで、SideStoreが自分でアプリのインストールと更新をできるようになります（[SideStoreのガイド（英語）](https://docs.sidestore.io/docs/installation/install)）。iOS 16以降ではデベロッパモードもオンにします。AltStore Classicも同じ流れで、WindowsかMacのAltServerを使います。
2. SideStoreで**Sources**を開き、**+**をタップして`https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/altstore-source.json`を追加します。iPhoneでは、[ダウンロードページ](site:download/#ios)のボタンが同じことをします。
3. そのソースから**Cyberworld Endless**をインストールします。
4. 起動すると[[ROMs_screen|ROMの画面]]が開きます。エグゼ6の枠をタップし、「ファイル」でROMのあるフォルダを選びます。

EUのApp Marketplace版であるAltStore PALでは入りません。Appleが公証したアプリしか入れられず、このソースを断ります（「missing a marketplaceID」）。

## ROMとセーブ

アプリは、選んだフォルダ（とその直下のフォルダ）の`.gba`ファイルだけを開き、エグゼ6の、あればエグゼ5とエグゼ4のコピーを、それぞれSHA-1で確かめて取ります。ほかの`.gba`は、断った理由つきで名前を出します。フォルダは起動のたびに見直すので、あとから入れたエグゼ5やエグゼ4は自動で入ります。iCloud Driveにあってまだ端末にないファイルは、先にダウンロードされます。大きなフォルダでは、エグゼ6のROMを「ファイル」で先にダウンロードしておきます。**FILES INSTEAD**なら、ファイルそのものを複数まとめて選べます。または、ROMを「ファイル」の**このiPhone内 › Cyberworld**に、好きなファイル名で置きます。

**このiPhone内 › Cyberworld**はアプリ自身のフォルダです。ROMのコピー、セーブ、`settings.ini`、`keys.ini`、`touch.ini`があり、セーブはそこから取り出せます。アプリを消すと、このフォルダも消えます。そのためゲームは、セーブのコピー`cyberworld-endless.cwsave`を、ROMのフォルダか、**SAVES › FILE › Folder**で選んだフォルダに置きます。再インストールのあと同じフォルダを選ぶと、ゲームがコピーを戻すかたずねます（[[Saves]]）。

## この機種でのちがい

ゲームは、ノッチとホームインジケータをよけて、タッチ操作を画面のまわりに描きます。押すと指先に軽い振動があります。iPhoneを回すと、タッチ操作は画面の下か横に移ります。コントローラー（MFi、Xbox、PlayStation）も使え、振動します。DualSenseのトリガー効果はありません（[[Controls]]）。

アプリをバックグラウンドに送っても、ランはロックマンが立っている場所のまま残ります。

## メモ

- **7日間。** 無料のApple IDでは、アプリの期限は7日です。SideStoreとAltStoreが自分で更新し、ソースに新しいバージョンが出ればすすめてきます。この機種では、ゲーム自身はアップデートを確かめません（[[Updates]]）。
- リリースページの`cyberworld-endless.ipa`はアプリだけのファイルで、ほかのインストーラー用です。アドホック署名なので、インストーラーが署名し直します。
- このアプリはiOSシミュレータでビルドして起動したもので、実機ではまだ動かしていません。報告を歓迎します（[[Reporting_bugs]]）。

## 歴史

- {{v|0.7.0}}：最初のiPhone・iPadアプリ。
- {{v|0.8.0}}：AltStore PALがソースを断るため、SideStoreを先に案内。
