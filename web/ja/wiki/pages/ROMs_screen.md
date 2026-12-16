---
title: ROMの画面
summary: ROMの画面は、PC、Mac、スマートフォンでゲームが最初に開く画面です。3つのカートリッジスロットがプレイヤーのROMを受け取って確かめ、セーブの保存場所も示します。
categories: Setup
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/code/screens.md, docs/engine/saves.md, src/launcher/launcher_text.c
redirects: Launcher
hatnote: ファイルそのものとチェックサムは[[ROMs|ROM]]へ。
image: shots/launcher-desktop.png
caption: Gregar、Team Colonelの隣に、青いラベルのBlue Moon
infobox:
  開くとき: 初回起動時。以降はタイトルのOptions → Game → ROMsかR
  機種: [[Windows]]、[[macOS]]、[[Linux]]、[[Steam_Deck]]、[[Android]]、[[iPhone_and_iPad]]
  スロット: BN6（必要）、BN5、BN4
  登場: {{v|0.11.0}}
---
**ROMの画面**は、PC、Mac、Android、iPhone、iPadで、ゲームがプレイヤーの[[ROMs|ROMファイル]]を受け取る画面です。カートリッジのスロットが3つあります。BN6 Cybeast Gregarが入れば**PLAY**でゲームが始まります。BN5とBN4は任意です。北米版BN5はTeam Colonelなら青、Double Team DSなら紫のラベルになります。BN4は最初に確認できた北米版の1本が入り、Red Sunなら赤、Blue Moonなら青のラベルになります。

## ROMを入れる

![BN4のスロットはまだ空き。下の行が、そのROMで加わるものを説明する](shots/launcher-bn4-line.png)

パソコンでは**CHOOSE FILES**で複数のROMをまとめて選べます。対応するROMを1本選ぶだけでも、同じフォルダにある残りのROMを探します。**ADD FOLDER**でフォルダを選ぶと、その直下のサブフォルダも調べます。ファイルやフォルダは、ROMの画面にもタイトル画面にもドロップできます。

スマホやタブレットでは**ADD FOLDER**でフォルダを登録するか、**ADD FILES**で複数の.gbaまたは.ndsファイルを選びます。エグゼ5やエグゼ4を先に選んでも、そのまま残ります。

ゲームが自分で見つけたROMは、もうスロットに入っています。探す場所は、ダウンロードフォルダ、EmuDeckとRetroDECKのフォルダ、ゲーム自身の`rom`フォルダです。ファイル選択がない環境（Steam Deckのゲームモード、`zenity`も`kdialog`もないLinux、Flatpakのサンドボックスなど）では、ファイルをダウンロードフォルダに置いてください。数秒で画面が見つけます。空きスロットの**SCAN AGAIN**は、すぐに探し直します。

どのファイルもSHA-1で確かめられ、合わないものは「BN6 Cybeast Falzar, not Gregar」のように理由つきで示されます（[[ROMs#What_is_refused|受け付けないファイル]]）。入ったカートリッジのラベルには、そのゲームの顔が出ます。画面が開くときにプレイヤーのROMから描いたもので、まわりのカートリッジはプロジェクト自身の絵です。

## 2回目からの起動

2回目からは、そのままタイトルへ進みます。この画面が自分から出てくるのは、BN6が見つからないときと、BN5かBN4がなくなったときだけです。あとからROMを足すには、タイトルのOptions → Game → ROMsかRで開き、スロットを選びます。**DONE**でタイトルに戻ります。

## セーブの場所

この画面は、[[Saves|セーブ]]の保存場所も示します。PCとMacではデータフォルダで、アンインストールしても残ります。アンインストールでアプリのファイルが消えるスマートフォンやタブレットでは、入れ直しに備えてコピーを置くフォルダの名前が出ます。ここで選んだROMのフォルダか、SAVESで選んだ別のフォルダです（[[Saves#The_automatic_copy|自動コピー]]）。ROMをファイルで選んだ場合は、フォルダを選ぶまでコピーの置き場所がありません。

SAVESは、タイトルの上と同じようにこの画面の上にも開きます。入れ直したあと、ROMのフォルダで見つかったコピーを、最初のランの前に戻せます。

## ほかの機種

携帯ゲーム機と家庭用ゲーム機には、ROMの画面がありません。ゲームは起動時に自分の`rom`フォルダとカードのいつものGBAフォルダを読み、見つからなければそのフォルダの名前を示します（[[Installation|インストール]]）。[[Browser|ブラウザ版]]では、プレイヤーのページに3つのスロットがあります。

## 歴史

- {{v|0.11.0}}：ROMの画面。スマートフォンでは、ROMのフォルダにセーブのコピー。
- {{v|0.20.0}}：3つ目のスロット、BN4 Red Sun。
- {{v|0.27.0}}：対応機種ではタイトルのOptions → GameからROMsを開けるように。Rも使用可能。パソコンではZIP内の.gbaにも対応。
- {{v|0.29.0}}：複数のROMやフォルダをまとめて追加できるようになり、準備できた本数を表示。

## ギャラリー

![デスクトップで](shots/launcher-desktop.png)
![縦に持ったスマートフォンで](shots/launcher-phone.png)
![ROMではないファイル。理由をそえて断られる](shots/launcher-refused.png)
![以前の2スロットと、BN4が加わった3スロット](shots/compare-launcher-bn4.png)
