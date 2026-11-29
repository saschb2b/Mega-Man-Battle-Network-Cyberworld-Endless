---
title: Windows
summary: 64ビットのWindows 10・11で遊ぶCyberworld Endless。自分でアップデートするインストーラー版と、何もインストールしないzip版。
categories: Systems
sources: docs/GUIDE.md, windows/README.txt, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
infobox:
  種類: パソコン
  ファイル: `cyberworld-endless-windows-x64-setup.exe`（インストーラー）か`cyberworld-endless-windows-x64.zip`
  必要なもの: Windows 10か11（64ビット）
  ROM: [[ROMs_screen|ROMの画面]]で選ぶ。コピーは`%LOCALAPPDATA%\cyberworld-endless\rom\`
  セーブ: `%LOCALAPPDATA%\cyberworld-endless\`
  オンライン: すべて
  アップデート: インストーラー版は自分で入れる
  対応開始: {{v|0.2.0}}
---
**Windows**版のCyberworld Endlessは、64ビットのWindows 10・11向けの1つの`.exe`で、インストーラーとzipの2通りがあります。中身は同じゲームですが、自分でアップデートするのはインストーラー版だけです。

## インストール

1. [ダウンロードページ](site:download/)から、どちらかを選びます。
   - `cyberworld-endless-windows-x64-setup.exe`は、サインイン中のユーザーだけにインストールします（管理者権限は不要）。スタートメニューと、希望すればデスクトップに追加します。削除は**設定 > アプリ**から。
   - `cyberworld-endless-windows-x64.zip`は、同じゲームのフォルダです。好きな場所に展開して`cyberworld-endless.exe`を実行します。
2. 署名がないので、最初は「WindowsによってPCが保護されました」と出ることがあります。**詳細情報**、**実行**の順に選びます。
3. 最初の起動で[[ROMs_screen|ROMの画面]]が開きます。ダウンロードフォルダにROMがあれば、もう枠に入っています。なければWindowsのファイル選択で選ぶか、ウィンドウにドロップします。**PLAY**でゲームが始まります。

## ROMとセーブ

ゲームは各ROMのコピーを`%LOCALAPPDATA%\cyberworld-endless\rom\`に置きます。[[Saves|セーブ]]、`settings.ini`、`keys.ini`、`runlog.txt`は`%LOCALAPPDATA%\cyberworld-endless\`にあります。アンインストールしてもこのフォルダは残ります。最初からやり直すときはフォルダを消します。コマンドラインの`--data-dir フォルダ`で別の場所にできます。

## この機種でのちがい

ゲームは、画面に収まるいちばん大きな整数倍のウィンドウで開きます。F11、Alt+Enter、オプションの[[Display]]のページでフルスクリーンに切りかわり、次も前のままで開きます。

キーボードか、コントローラー（Xbox、PlayStation、Switchなど）で遊びます。キー配置はカプコンのPC版と同じ：WASDか矢印キーで移動、JかXがA、KかZがB、QとEがLとR、EnterがSTART、RかBackspaceがSELECT。キーは位置で決まり、`keys.ini`かオプションの[[Controls]]で変えられます。Escapeを2回で終了。コントローラーではBackとStartを1秒押し、もう一度。

Discordのアプリを開いていると、フレンドにランの進みぐあいが見えます（[[Discord_presence]]）。

## メモ

- **アップデート。** インストーラー版は、新しいインストーラーをダウンロードして終了し、管理者の確認もクリックもなしで上書きインストールして、また起動します。zip版はダウンロードページを開きます。itchアプリで入れたものは、itchアプリがアップデートします（[[Updates]]）。
- **Steam。** Steamの**非Steamゲームをマイライブラリに追加**で`cyberworld-endless.exe`を選べます。
- `.exe`にはSDL2とGBAのコアが入っていて、ほかに何もインストールしません。

## 歴史

- {{v|0.2.0}}：最初のWindows版。インストーラーとzip。
- {{v|0.5.0}}：インストーラーの名前が`cyberworld-endless-setup-x64.exe`から今の名前に。
- {{v|0.22.0}}：インストーラー版が自分でアップデート。
