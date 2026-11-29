---
title: macOS
summary: macOS 11以降のMacで遊ぶCyberworld Endless。AppleシリコンとIntelの両方に対応した1つのアプリで、最初だけ「プライバシーとセキュリティ」から開く。
categories: Systems
sources: docs/GUIDE.md, macos/README.txt, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
redirects: Mac
infobox:
  種類: パソコン
  ファイル: `cyberworld-endless-macos.dmg`
  必要なもの: macOS 11以降（AppleシリコンかIntel）
  ROM: [[ROMs_screen|ROMの画面]]で選ぶ。コピーは`~/Library/Application Support/cyberworld-endless/rom/`
  セーブ: `~/Library/Application Support/cyberworld-endless/`
  オンライン: すべて
  アップデート: 手動：新しい`.dmg`
  対応開始: {{v|0.2.0}}
---
**macOS**版のCyberworld Endlessは、AppleシリコンとIntelのMac（macOS 11以降）で動く1つのアプリで、`.dmg`に入っています。Appleの公証を受けていないので、最初の起動だけシステム設定で許可が必要です。

## インストール

1. [ダウンロードページ](site:download/)から`cyberworld-endless-macos.dmg`をダウンロードして開きます。
2. **Cyberworld Endless**を「アプリケーション」にドラッグします。
3. 最初の起動は止められます。**システム設定 > プライバシーとセキュリティ**を開き、Cyberworld Endlessの横の**このまま開く**を選んで確認します。macOS 14以前では、アプリをControlキーを押しながらクリックして**開く**を選びます。
4. [[ROMs_screen|ROMの画面]]が開きます。ダウンロードフォルダにROMがあれば、もう枠に入っています。なければMacのファイル選択で選ぶか、ウィンドウにドロップします。

## ROMとセーブ

ROMのコピー、[[Saves|セーブ]]、`settings.ini`、`keys.ini`は`~/Library/Application Support/cyberworld-endless/`にあります。アプリを消しても、このフォルダは残ります。

## この機種でのちがい

ゲームは、画面に収まるいちばん大きな整数倍のウィンドウで開きます。F11、Option+Return、オプションの[[Display]]のページでフルスクリーンに。Command-Qで終了します。

キー配置はパソコン版に共通：WASDか矢印キーで移動、JかXがA、KかZがB、QとEがLとR、ReturnがSTART、RかDeleteがSELECT。キーは位置で決まり、`keys.ini`かオプションの[[Controls]]で変えられます。Xbox、PlayStation、Switchなど、macOSが対応するコントローラーが使えます。

Discordのアプリを開いていると、フレンドにランの進みぐあいが見えます（[[Discord_presence]]）。

## メモ

- **公証なし。** 公証には有料のApple Developerアカウントが必要です。アプリはアドホック署名なので、macOSが確認を求めます。
- **アップデート。** Mac版は、まだ新しいバージョンを確かめません。新しいリリースの`.dmg`から、古いアプリの上にドラッグします。セーブは残ります（[[Updates]]）。
- ビルドにはAppleのSDKが必要なため、アプリはプロジェクトのCIがMac上で作っています。

## 歴史

- {{v|0.2.0}}：最初のmacOS版。
