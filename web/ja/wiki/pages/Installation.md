---
title: インストール
summary: Cyberworld Endlessを14の対応機種に入れる方法。機種ごとのファイル、ROMの置き場所、ちがいの一覧。
categories: Systems, Setup
sources: docs/GUIDE.md, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md, web/download/index.html
redirects: Install
hatnote: ROMのファイルそのものについては[[ROMs]]へ。ソースからのビルドは[[Building]]へ。
---
**インストール**の方法は機種ごとにちがいます。Cyberworld Endlessは14の機種で動き、それぞれに専用のダウンロードがあります。どの機種でも必要なのは、プレイヤー自身の、エグゼ6 グレイガ、エグゼ5 DS、エグゼ4の[[ROMs|ROM]]です。このページは機種を種類ごとに並べた一覧で、手順は各機種のページにあります。

![ROMの画面。パソコンでの最初の起動](shots/launcher-desktop.png)

## どの機種でも必要なもの

- **その機種のファイル。** すべて[リリースページ](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases)にそろっています。サイトの[ダウンロードページ](site:download/)は、開いた機種のものを先頭に出し、ほかも全部並べます。どれも無料です。
- **ROM。** 『ロックマンエグゼ6 電脳獣グレイガ』の、改造していない`.gba`ファイル。自分のカートリッジから吸い出したものです。[[Battle_Network_5|エグゼ5 DS]]と[[Battle_Network_4|エグゼ4]]も必要です。どれも日本版か北米版を使えます。ダウンロードにカプコンのデータは入っておらず、ROMがなければゲームは始まりません。ファイル名は何でもかまいません。ゲームが中身を確かめます。ROMのそろったパソコンから、同じネットワークのAndroid端末、PortMasterの携帯ゲーム機、ほかのパソコンへコピーすることもできます（[[ROMs_screen#From_another_computer|ほかのパソコンから]]）。
- **ゲーム機ではカスタムファームウェア。** ほかのゲームのROMを動かして書きかえるゲームは、署名つきのタイトルにはなれません。任天堂とソニーの機種では、自作ソフトとして入れるしかありません。

パソコン、スマホ、タブレットでは、最初の起動で[[ROMs_screen|ROMの画面]]が開き、そこでファイルを選びます。携帯ゲーム機と据え置き機では、決まったフォルダにROMをコピーします。GBAやDSのゲームをよく置くフォルダも探します。

## パソコン

| 機種 | ファイル | ROM | ちがい |
| --- | --- | --- | --- |
| [[Windows]] 10・11（64ビット） | `cyberworld-endless-windows-x64-setup.exe`（インストーラー）か`cyberworld-endless-windows-x64.zip` | ROMの画面。ダウンロードフォルダにあれば自動 | 署名なし：**詳細情報**→**実行**。インストーラー版は自分でアップデート |
| [[macOS]] 11以降 | `cyberworld-endless-macos.dmg` | ROMの画面。ダウンロードフォルダにあれば自動 | 公証なし：システム設定で**このまま開く** |
| [[Linux]]（x86-64） | `cyberworld-endless-x86_64.AppImage`、`cyberworld-endless.flatpak`、`cyberworld-endless_amd64.deb`、`cyberworld-endless-linux-x86_64.tar.gz` | ROMの画面。ダウンロードフォルダ、EmuDeck・RetroDECKのフォルダにあれば自動 | AppImageは自分でアップデート。`--add-to-steam` |

## 携帯ゲーム機

| 機種 | ファイル | ROM | ちがい |
| --- | --- | --- | --- |
| [[Steam_Deck]] | `cyberworld-endless.flatpak` | EmuDeck・RetroDECKのフォルダ、またはダウンロードフォルダ | コマンド1行でSteamに追加。ゲームモードでは5倍 |
| [[PortMaster]]対応の携帯ゲーム機（AmberELEC、ArkOS、Knulli、muOS、ROCKNIXなど） | `cyberworld-endless-portmaster.zip` | `ports/cyberworld/rom/`、または`gba/`と`nds/` | 全画面。自分でアップデート |
| [[New_3DS]]、New 3DS LL、New 2DS LL（Luma3DS） | `cyberworld-endless.cia`（FBIでQRコードから入れるHOMEメニューのタイトル）か、Homebrew Launcher用の`cyberworld-endless.3dsx` | `sdmc:/3ds/cyberworld-endless/rom/` | 下画面がPET。立体視。[[NetBattles|ネットバトル]]なし |
| [[Nintendo_Switch]]（Atmosphère） | `cyberworld-endless.nro` | `sdmc:/switch/cyberworld-endless/rom/` | ゲームの上で開いたHomebrew Menuから起動 |
| [[PS_Vita]]、PS TV（HENkakuかh-encore） | `cyberworld-endless.vpk` | `ux0:data/cyberworld-endless/rom/` | 閉じるとその場で終了 |
| [[PSP]]-2000以降（6.61 PROかARK-4） | `cyberworld-endless-psp.zip` | `PSP/GAME/cyberworld-endless/rom/` | オフライン。GBAコアが別 |

## 据え置き機

| 機種 | ファイル | ROM | ちがい |
| --- | --- | --- | --- |
| [[PS4]]（GoldHEN） | `cyberworld-endless.pkg` | `/data/cyberworld-endless/rom/`かUSBドライブ | 統計を送らない。アップデートを確かめない |
| [[PS5]]（ジェイルブレイク済み、ShadowMountPlus） | `cyberworld-endless-ps5.zip` | `/data/cyberworld-endless/rom/`かUSBドライブ | ネイティブアプリ。タッチパッドがSELECT |

## スマホ・タブレット

| 機種 | ファイル | ROM | ちがい |
| --- | --- | --- | --- |
| [[Android]] 5以降 | `cyberworld-endless.apk` | ROMの画面：ROMのあるフォルダを選ぶ | タッチ操作。2画面目はPET。ダウンロードページから更新 |
| [[iPhone_and_iPad]]（iOS 14以降） | SideStoreかAltStore Classicのソース`altstore-source.json`、または`cyberworld-endless.ipa` | ROMの画面：「ファイル」のフォルダを選ぶ | 自分のApple IDで入れ、7日ごとに更新 |

## ブラウザ

| 機種 | ファイル | ROM | ちがい |
| --- | --- | --- | --- |
| 今の[[Browser|ブラウザ]]（スマホでも） | なし：[プレイヤー](site:play/) | プレイヤーのカートリッジ枠へ。ブラウザのストレージに保存 | インストール不要。何もアップロードしない |

## 機種ごとのオンライン、セーブ、アップデート

PSP以外のすべての機種が[[Net_Square|ネットスクエア]]につながります。ネットバトルは、そのうちNew 3DS以外のすべてでできます。ネットスクエアに入れる機種は、[[Saves|セーブ]]の送信、受信、同期もできます。

| 機種 | オンライン | セーブの場所 | 新しいバージョン |
| --- | --- | --- | --- |
| Windows | すべて | `%LOCALAPPDATA%\cyberworld-endless\` | インストーラー版は自分で入れる。zip版はダウンロードページを開く |
| macOS | すべて | `~/Library/Application Support/cyberworld-endless/` | 手動：新しい`.dmg` |
| Linux | すべて | `~/.local/share/cyberworld-endless/` | AppImageは自分で入れる。ほかはダウンロードページを開く |
| Steam Deck | すべて | Flatpakのデータフォルダ | Linuxと同じ |
| PortMaster | すべて | `ports/cyberworld/savedata/` | 自分で入れる |
| New 3DS | ネットバトル以外 | `sdmc:/3ds/cyberworld-endless/` | `.3dsx`は自分で入れる。CIAはQRコードを出す |
| Nintendo Switch | すべて | `sdmc:/switch/cyberworld-endless/` | 自分で入れる |
| PS Vita | すべて | `ux0:data/cyberworld-endless/` | リリースへのQRコードを出す |
| PSP | なし | EBOOTの横 | 手動：新しいzipを上書き |
| PS4 | すべて | `/data/cyberworld-endless/` | 手動：新しいパッケージ |
| PS5 | すべて | `/data/cyberworld-endless/` | Prospero Storeを案内 |
| Android | すべて | アプリのストレージ。コピーはROMのフォルダ | ダウンロードページを開く |
| iPhone・iPad | すべて | 「ファイル」の**このiPhone内 › Cyberworld**。コピーはROMのフォルダ | SideStoreかAltStoreから |
| ブラウザ | すべて | ブラウザのストレージ | 何もしなくてよい：ページがいつも最新 |

新しいバージョンをゲームがどう知り、**Update now**が何をするかは[[Updates]]へ。

## タッチ画面

タッチ画面（スマホ、タブレット、そのブラウザ、PS Vita）では、ゲームが自前の十字キーとボタンを親指に合う大きさで画面のまわりに描きます。大きさと位置を変えるMENUボタンも付きます。コントローラーかキーボードを使うと消え、画面にさわるとまた出ます。くわしくは[[Controls]]へ。

## メモ

- ファイルの昔の名前：PortMaster版は0.6.0まで`cyberworld-endless-rocknix-portmaster.zip`、0.4.0までは`cyberworld.zip`でした。そのころ、Windowsのインストーラーは`cyberworld-endless-setup-x64.exe`、サイトのファイルは`cyberworld-endless-web.zip`でした。
- リリースページの`cyberworld-endless-website.zip`は、サイトとプレイヤーを自分でホストするためのファイルです。遊ぶのには要りません。
- 旧型の3DS・2DS、PSP-1000、ニンテンドーDSには対応していません。前の2つは速さかメモリが、DSはその両方が足りません。
- セーブはどの機種でも同じものです。ある機種で始めたランを、ほかの機種で続けられます（[[Saves]]）。
- ROMが見つからない、ファイルが断られる、というときのメッセージと意味は[[Troubleshooting]]にあります。

## 歴史

- {{v|0.1.0}}：PortMaster対応の携帯ゲーム機、Linux PC（アーカイブ、AppImage、`.deb`、Steam Deck向けのFlatpak）、ブラウザ。
- {{v|0.2.0}}：WindowsとmacOS。ゲームが専用の画像つきで自分をSteamに追加。
- {{v|0.3.0}}：Android。
- {{v|0.4.0}}：New 3DS（`.3dsx`とCIA）。
- {{v|0.7.0}}：iPhone・iPad。PortMaster版の名前が、PortMasterの動くすべてのファームウェア向けに。
- {{v|0.18.0}}：Nintendo Switch、PS Vita、PS4、PS5。
- {{v|0.22.0}}：PSP。ゲームが新しいバージョンを確かめ、できる機種では自分で入れる。
