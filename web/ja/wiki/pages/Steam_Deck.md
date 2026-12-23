---
title: Steam Deck
summary: Steam Deckで遊ぶCyberworld Endless。Linux版のFlatpakをDiscoverから入れ、Konsoleのコマンド1行で専用の画像つきでSteamに追加する。
categories: Systems
sources: docs/GUIDE.md, linux/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: Deck
infobox:
  種類: 携帯ゲーム機
  ファイル: `cyberworld-endless.flatpak`（またはAppImage）
  必要なもの: インストールのときだけデスクトップモード
  ROM: EmuDeck・RetroDECKのフォルダか、ダウンロードフォルダから自動で見つける
  セーブ: `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/`
  オンライン: すべて
  アップデート: Flatpakはダウンロードページを開く。AppImageは自分で入れる
  対応開始: {{v|0.1.0}}
---
**Steam Deck**では、Cyberworld Endlessの[[Linux]]版が動きます。おすすめはFlatpakで、SteamOSがソフトを入れるのと同じやり方です。コマンド1行でライブラリ用の画像つきでSteamに追加でき、ゲームモードではSteamがDeckの操作をゲームに渡します。

## インストール

1. デスクトップモードで、[ダウンロードページ](site:download/)から`cyberworld-endless.flatpak`をダウンロードして開きます。Discoverが、必要なランタイム（Flathubから）といっしょにインストールします。
2. コマンド1行でSteamに追加します（[[#Adding_it_to_Steam|下の節]]）。
3. ゲームモードに戻ると、ライブラリの**非Steam**にゲームがあります。
4. ROM：EmuDeckかRetroDECKを使っていれば、することはありません。そうでなければ、`.gba`と`.nds`のファイル（`.zip`のままでもかまいません）をダウンロードフォルダに置きます。

## Steamに追加する

デスクトップモードで**Konsole**を開き、次の1行を貼り付けます。

```bash
python3 "$(flatpak info --show-location io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless)/files/share/cyberworld-endless/steam/add-to-steam.py"
```

スクリプトは、Steamをいったん閉じてよいかたずねます（Steamは起動のときにしかゲームの一覧を読まないため）。そのあとゲームを追加して、Steamを開き直します。ゲームはSteam以外のゲームとして、専用のカプセル画像、バナー、ロゴ、アイコンつきでライブラリに入ります。画像はこのゲームのために描いたもので、ROMからのものはありません。再インストールのあとは、もう一度実行します。末尾に`--remove`を付けると項目を消します。前にSteamの**Steamに追加**で作った項目は、場所とプレイ時間をそのままに、画像だけ付きます。

画像なしでよければ、アプリケーションメニューの**Cyberworld Endless**を右クリックして**Steamに追加**を選びます。

AppImageも使えます。右クリックして**プロパティ**、**パーミッション**、**実行可能**にし、デスクトップモードで一度起動します。アプリケーションメニューとSteamへの追加（画像つき）をすすめてきます。

## ROMとセーブ

ゲームは、Deck本体とSDカードの`Emulation/roms`と`retrodeck/roms`にある`gba`と`nds`のフォルダを探し、中身でROMを見分けて、自分用のコピーを取ります。ダウンロードフォルダのROMは、[[ROMs_screen|ROMの画面]]が数秒で見つけます。ファイル選択のないゲームモードでも同じです。デスクトップモードなら、その画面でファイルを選べます。

[[Saves|セーブ]]は`~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/`にあり（AppImageでは`~/.local/share/cyberworld-endless/`）、SteamOSのアップデートでも消えません。

## この機種でのちがい

ゲームモードでは全画面で、Deckの1280x800に5倍（1200x800）で映ります。

DeckのA、B、L1、R1がGBAのA、B、L、R。メニューボタン（☰）がSTART、ビューボタン（⧉）がSELECTです。終了は、ビューとメニューを1秒押してもう一度。またはSTEAMボタンの**ゲームを終了**。

Deck OLEDでは、ゲームのリフレッシュレートを60Hzにします（**…**ボタン、**パフォーマンス**、**リフレッシュレート**。ゲームごとのプロファイルをオンに）。ゲームはGBAと同じ毎秒60フレームで動くので、OLEDの90Hzでは1フレームが1回か2回、交互に表示され、少しカクつきます。90Hzのままにして、オプションの[[Display]]のページでSmooth motionをオンにする手もあります。

## メモ

- **アップデート。** Flatpak版はダウンロードページを開きます。デスクトップモードで、新しいFlatpakを上から入れます。AppImageは同じファイル名で自分を新しくするので、Steamのショートカットはそのまま使えます（[[Updates]]）。
- 統計では、Deckは独立した機種として数えられます（[[Anonymous_statistics]]）。

## 歴史

- {{v|0.1.0}}：Flatpak。ゲームモードでは5倍の全画面。
- {{v|0.2.0}}：ゲームがライブラリ用の画像つきで自分をSteamに追加。
