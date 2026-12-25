---
title: PortMaster
summary: PortMasterのポートとしてのCyberworld Endless。PortMasterが動くファームウェア（AmberELEC、ArkOS、Knulli、muOS、ROCKNIXなど）の携帯ゲーム機向けで、portsにフォルダを、そのromフォルダにROMを置く。
categories: Systems
sources: docs/GUIDE.md, port/README.md, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
image: shots/portmaster.png
caption: ポートに付くスクリーンショット。640x480でのバトル
infobox:
  種類: 携帯ゲーム機
  ファイル: `cyberworld-endless-portmaster.zip`
  必要なもの: PortMasterが動くファームウェア：AmberELEC、ArkOS、Knulli、muOS、ROCKNIXなど
  ROM: `ports/cyberworld/rom/`、または`gba/`と`nds/`
  セーブ: `ports/cyberworld/savedata/`
  オンライン: すべて
  アップデート: 自分で入れる
  対応開始: {{v|0.1.0}}
---
**PortMaster**版のCyberworld Endlessは、PortMasterが動くファームウェア（AmberELEC、ArkOS、Knulli、muOS、ROCKNIXなど）の携帯ゲーム機向けです。このゲームが最初に作られた機種で、開発にはRetroid NovaとRetroid Pocket Flip 2を使いました。

## インストール

1. [ダウンロードページ](site:download/)から`cyberworld-endless-portmaster.zip`をダウンロードして展開します。
2. `cyberworld/`と`Cyberworld Endless.sh`を、PortMasterがポートを置く`ports`フォルダにコピーします（たとえばROCKNIXでは`/storage/roms/ports/`）。
3. `ports`の隣にある`gba`と`nds`のフォルダのROMはそのまま使えます。`ports/cyberworld/rom/`にコピーしてもかまいません。エグゼ6、エグゼ5、エグゼ4が別々のフォルダに分かれていても探します。
4. ゲームリストを更新して、**Cyberworld Endless**を起動します。

最初の起動では、ゲームの立ち上がりを一度記録するので、数秒かかります。次からはすぐ始まります。

## ROMとセーブ

この機種に[[ROMs_screen|ROMの画面]]はありません。`ports/cyberworld/rom/`、`gba/`、`nds/`を起動時に探します。足りないときに出るROM CHECKの画面では、ゲームを開いている同じネットワークのパソコンからコピーできます。Aを押し、パソコンの側でYesと答えてください（[[ROMs_screen#From_another_computer|ほかのパソコンから]]）。[[Saves|セーブ]]は`ports/cyberworld/savedata/`、`settings.ini`は`ports/cyberworld/`、最後の起動の出力は`ports/cyberworld/log.txt`にあります。

## この機種でのちがい

ゲームは画面いっぱいに映ります。240x160の画面は、うまく収まるところでは整数倍：1280x960の画面で5倍、1920x1080で6倍、まわりは黒。整数倍だと画面が許す大きさより4分の1以上小さくなるところでは、画面いっぱいに広げます。640x480の画面では、480x320ではなく640x427です。ほかの映し方は、オプションの[[Display]]のページにあります。

本体のボタンがGBAのボタンです。SELECTを押しているあいだレイヤーのマップが出て、SELECTとSTARTで終了します（[[Controls]]）。

[[Anonymous_statistics|匿名の統計]]についてたずねるのは、ファームウェアにlibcurlがあるときだけです。なければ、たずねません。

## メモ

- **アップデート。** **Update now**が新しいバージョンをダウンロードし、ゲームが終了します。PortMasterのメッセージが出て、ランチャーが入れかえるあいだ電源を切らないよう求めます。セーブとROMはフォルダに残り、ゲームがまた起動します。途中で電源が切れたら、次の起動で古いバージョンに戻ります。ランチャーが0.22.0より古いとき（フォルダを手でコピーした場合）は、ゲームが閉じるときに自分で入れかえるので、ポートの一覧からまた起動します。python3のないファームウェアでは、リリースページを案内します（[[Updates]]）。
- ポートのバイナリは、PortMasterが対応するどのファームウェアのものより古いglibc向けに作ってあるので、zip 1つですべてに使えます。
- パソコン、Mac、Android端末では、その機種のダウンロードを使ってください（[[Installation]]）。

## 歴史

- {{v|0.1.0}}：最初のバージョン。Retroid NovaとRetroid Pocket Flip 2向けに作ったPortMasterのランチャー。
- {{v|0.5.0}}：それまでROCKNIXのglibcが必要だったのを、ArkOS、AmberELEC、muOS、Knulliのものより古いglibc向けにビルド。構成もPortMasterのポートと同じに。
- {{v|0.7.0}}：PortMasterの動くすべてのファームウェア向けの名前に。ファイルは`cyberworld-endless-portmaster.zip`。
- {{v|0.22.0}}：ポートが自分でアップデート。
- {{v|0.29.0}}：`ports`と同じ階層の`gba`フォルダも検索先に追加。
- {{v|0.30.0}}：ROM CHECKで、同じネットワークのパソコンからROMをコピーできるように。
