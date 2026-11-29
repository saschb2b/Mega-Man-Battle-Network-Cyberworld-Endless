---
title: Linux
summary: x86-64のLinux PCで遊ぶCyberworld Endless。自分でアップデートするAppImage、.deb、Flatpak、ただのフォルダの4通りで、どれもメニューに入る。
categories: Systems
sources: docs/GUIDE.md, linux/README.md, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
image: shots/launcher-desktop.png
caption: Linux PCでのROMの画面。エグゼ6とエグゼ5が枠に入っている
infobox:
  種類: パソコン
  ファイル: `cyberworld-endless-x86_64.AppImage`、`cyberworld-endless_amd64.deb`、`cyberworld-endless.flatpak`、`cyberworld-endless-linux-x86_64.tar.gz`
  必要なもの: x86-64、glibc 2.34以降（Ubuntu 22.04、Debian 12、Fedora 35以降）
  ROM: [[ROMs_screen|ROMの画面]]で選ぶ。コピーは`~/.local/share/cyberworld-endless/rom/`
  セーブ: `~/.local/share/cyberworld-endless/`
  オンライン: すべて
  アップデート: AppImageは自分で入れる
  対応開始: {{v|0.1.0}}
---
**Linux**版のCyberworld Endlessは、glibc 2.34以降のx86-64のディストリビューションで動き、AppImage、`.deb`、Flatpak、アーカイブの4通りがあります。[[Steam_Deck]]も同じビルドで、専用のページがあります。

## インストール

[ダウンロードページ](site:download/)から1つ選びます。はじめの3つは、メニューの項目と、ドックに固定できるアイコンが付きます。

- **AppImage**（どのディストリビューションでも）：`cyberworld-endless-x86_64.AppImage`をダウンロードし、実行可能にして（`chmod +x`か、ファイルのプロパティ）起動します。最初の起動で、アプリケーションメニューへの追加をすすめてきます。libfuse2は要りません。
- **.deb**（Debian、Ubuntu、Mint、Pop!_OS）：`cyberworld-endless_amd64.deb`をソフトウェアセンターで開くか、`sudo apt install ./cyberworld-endless_amd64.deb`。削除はほかのパッケージと同じです。
- **Flatpak**（Flatpakのあるディストリビューション）：`cyberworld-endless.flatpak`をソフトウェアセンターで開くか、`flatpak install --user cyberworld-endless.flatpak`。
- **アーカイブ**：`cyberworld-endless-linux-x86_64.tar.gz`は同じゲームのただのフォルダです。好きな場所に展開して`./cyberworld-endless`を実行します。`./install.sh`でメニューに追加、`./install.sh --remove`で取り消し。

最初の起動で[[ROMs_screen|ROMの画面]]が開きます。ダウンロードフォルダか、EmuDeck・RetroDECKのフォルダにROMがあれば、もう枠に入っています。なければファイルを選ぶか（`zenity`か`kdialog`があればファイル選択が開きます）、ウィンドウにドロップします。Flatpakのサンドボックスのようにファイル選択がないところでは、ファイルをダウンロードフォルダに置きます。画面が数秒で見つけます。

## ROMとセーブ

ゲームは各ROMのコピーを`~/.local/share/cyberworld-endless/rom/`に、[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`runlog.txt`を`~/.local/share/cyberworld-endless/`（または`$XDG_DATA_HOME/cyberworld-endless`）に置きます。Flatpakでは`~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/`です。`--data-dir DIR`で別の場所にできます。

## この機種でのちがい

ゲームは、画面に収まるいちばん大きな整数倍のウィンドウで開きます。F11、Alt+Enter、オプションの[[Display]]のページでフルスクリーンに切りかわり、次も前のままで開きます。コマンドラインの`--fullscreen`と`--window`が優先です。SteamのゲームモードやBig Pictureから起動すると、全画面になります。

キーボードか、SDLが対応するコントローラーで遊びます。キー配置はカプコンのPC版と同じ：WASDか矢印キーで移動、JかXがA、KかZがB、QとEがLとR、EnterがSTART、RかBackspaceがSELECT。キーは位置で決まり、`keys.ini`かオプションの[[Controls]]で変えられます。Escapeを2回で終了。コントローラーではBackとStartを1秒押し、もう一度。

SDL2は同梱で、X11かWayland、PipeWire・PulseAudio・ALSAのうちシステムにあるものを使います。Discordのアプリを開いていると、フレンドにランの進みぐあいが見えます。FlatpakはDiscordのアプリにも、DiscordのFlatpakにも届きます（[[Discord_presence]]）。

## メモ

- **アップデート。** AppImageは、新しいAppImageを同じファイル名で古いものの上にダウンロードして起動します。メニューの項目やSteamのショートカットはそのまま使えます。Flatpak、`.deb`、アーカイブはダウンロードページを開きます。itchアプリで入れたものは、itchアプリがアップデートします（[[Updates]]）。
- **Steam。** Steamが入っていれば、デスクトップからの最初の起動で、ライブラリ用の画像つきでSteamへの追加をすすめてきます。あとからは`--add-to-steam`で（AppImageなら`./cyberworld-endless-x86_64.AppImage --add-to-steam`）。Steamはいったん閉じて開き直します。Flatpakでのやり方は[[Steam_Deck]]のページにあります。
- Flatpakのネットワーク権限は、オンラインと[[Anonymous_statistics|匿名の統計]]のためだけです。`flatpak override --unshare=network`で外せて、そのときゲームは統計についてたずねません。

## 歴史

- {{v|0.1.0}}：アーカイブ、AppImage、`.deb`、Flatpak。
- {{v|0.2.0}}：ゲームがライブラリ用の画像つきで自分をSteamに追加。
- {{v|0.22.0}}：AppImageが自分でアップデート。
