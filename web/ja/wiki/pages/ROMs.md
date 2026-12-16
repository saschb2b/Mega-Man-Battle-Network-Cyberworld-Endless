---
title: ROM
summary: Cyberworld Endlessが使うROMファイル（北米版のエグゼ6 Cybeast Gregar、あれば北米版のエグゼ5 Team ColonelまたはDouble Team DSとエグゼ4 Red Sun または Blue Moon）、そのSHA-1、受け付けないファイルとその理由、そしてゲームが同梱されていない理由。
categories: Setup
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/game/fidelity.md, docs/multirom/index.md, src/core/rom.c, src/launcher/launcher_text.c, web/play/index.html
redirects: ROM
hatnote: ファイルを入れる画面は[[ROMs_screen|ROMの画面]]へ。追加の2本がランに加えるものは[[Battle_Network_5|エグゼ5]]と[[Battle_Network_4|エグゼ4]]へ。
image: shots/launcher-bn4-line.png
caption: BN6とBN5はスロットに入り、BN4はまだ空き
infobox:
  必要: 北米版エグゼ6『Mega Man Battle Network 6: Cybeast Gregar』
  あれば使える: 北米版エグゼ5『Team Colonel』または『Double Team DS』、北米版エグゼ4『Red Sun』または『Blue Moon』
  形式: 改造していない`.gba`（8 MiB）または`.nds`（32 MiB）
  確かめ方: SHA-1
  同梱: なし。プレイヤー自身のもの
---
**ROM**は、Cyberworld Endlessが動かすゲームのファイルです。必要なのは1本、北米版エグゼ6『Mega Man Battle Network 6: Cybeast Gregar』の、自分のカートリッジから吸い出した改造していない`.gba`ファイル。北米版エグゼ5『Battle Network 5: Team Colonel』または『Double Team DS』と北米版エグゼ4『Battle Network 4: Red Sun』または『Blue Moon』は、あれば使います。プロジェクトのダウンロードにもページにも、ROMは入っていません。

日本版の『ロックマンエグゼ6 電脳獣グレイガ』『電脳獣ファルザー』には、まだ対応していません。ゲーム内の文章は、北米版の英語のままです。

## ファイル

| ゲーム | 必要 | ゲームコード | SHA-1 |
| --- | --- | --- | --- |
| 北米版エグゼ6『Mega Man Battle Network 6: Cybeast Gregar』 | はい | `BR5E` | `89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6` |
| 北米版エグゼ5『Mega Man Battle Network 5: Team Colonel』 | いいえ | `BRKE` | `5f472f78d8de2df01d5039e045c043cb40969a39` |
| 北米版エグゼ5『Mega Man Battle Network 5: Double Team DS』 | いいえ | `A5TE` | `251ac54ed93e680a64b2fc51f2b806d6b768acfc` |
| 北米版エグゼ4『Mega Man Battle Network 4: Red Sun』 | いいえ | `B4WE` | `a97e96a7da03abd70f7953328e511b9fa29179f1` |
| 北米版エグゼ4『Mega Man Battle Network 4: Blue Moon』 | いいえ | `B4BE` | `5e017c803ddc768efb8010314b46bc17e9757f71` |

ファイル名は関係ありません。ゲームはファイルのヘッダにあるゲームコードを読み、次にファイル全体のSHA-1を計算して、両方が合うものだけを受け付けます。GBA版は8 MiB、DS版は32 MiBです。

パソコン、ブラウザ、PortMaster携帯機、ゲーム機では、.gbaまたは.ndsを1本ずつ.zipに入れたまま使えます。AndroidとiOSのアプリでは先に取り出してください。

追加の2本は、エグゼ6と同じフォルダでも別の検索先でも使えます。読み込むと、そのゲームのエリア、ウイルス、チップ、ナビが[[Run|ラン]]に加わってエグゼ6のエンジンで戦い、起動時にタイトルの右上に「BN5 found」「BN4 found」と出ます。あとから置いたROMは、次の起動で見つかります。

## 受け付けないファイル

3本のどれでもないファイルは受け付けず、ゲームがその理由を英語で示します。それ以上のことは起きません。プレイヤーのファイルが書きかえられることはありません。

| ファイル | ゲームの表示 |
| --- | --- |
| もう一方のバージョン（Cybeast Falzar、Team ProtoMan） | その名前と、使えるバージョン：「BN6 Cybeast Falzar, not Gregar」 |
| ほかの地域の版（欧州版、日本版のロックマンエグゼ） | その名前と「not the USA version」 |
| ゲームは合っているが、パッチ済み、切り詰め、吸い出しミス | 「changed: patched, trimmed or a bad dump」 |
| Android・iOSアプリの.zip、ブラウザで40 MiBを超える.zip、またはどの機種でも.7zや.rar | 先にROMを取り出してください |
| ファイルのサイズが違う | GBA版は8 MiB、DS版は32 MiBの未改造のROMを使います |
| ほかのGBAのゲーム | 「not a supported ROM」とそのゲームコード |

Cybeast Falzar、ほかの地域の版、アドバンスドコレクションのデータには、まだ対応していません。理由はどれも同じです。エンジンは、ひとつのゲームのひとつのバージョンで突き止めたアドレスからエグゼ6のデータを読み、コードを呼んでいて、ほかのバージョンではそれが別の場所にあります。パッチを当てたファイルも、パッチの内容にかかわらず同じ理由で動きません。

## ファイルの置き場所

PC、Mac、Android、iPhone、iPadでは、[[ROMs_screen|ROMの画面]]が受け取ります。ファイルやフォルダを選べます。パソコンではウィンドウにドロップする方法もあります。ダウンロードフォルダとEmuDeck・RetroDECKのフォルダは、ゲームが自分で探します。[[Browser|ブラウザ版]]では、プレイヤーのページに同じ3つのスロットがあります。

携帯ゲーム機と家庭用ゲーム機では、ゲーム自身の`rom`フォルダに入れるか、カードのGBAのゲームを置いている場所にそのまま置きます。機種ごとのフォルダは[[Installation|インストール]]にあります。

## ゲームが同梱されていない理由

ROMこそがゲームだからです。エグゼ6のバトル、チップ、ウイルス、PET、ショップ、音楽は、すべて組み込みのmGBAコアの上でROMから動いています。Cyberworld Endlessはそのまわりにネットを組み立て、ランを進めます。ダウンロードにもページにもカプコンのデータは入っていないので、ROMがなければゲームはありません。これは非公式のファンプロジェクトで、カプコンとは関係がなく、承認も受けていません。どの部分がだれのものかは[[Fidelity|原作との関係]]にまとめてあります。

## ファイルの扱い

ゲームはファイルを読むだけで、書きこみません。書きかえるのは、メモリ上のコピーだけです。

ブラウザ版も、ROMをアップロードしません。プレイヤーのページはエグゼ6のROM（追加すればエグゼ5とエグゼ4も）を確かめ、セーブと一緒に、端末のブラウザ内のストレージ（IndexedDB）に保存します。次からはすぐに始まり、メニューの**すべて消去**で消せます。

ほかの経路でROMが外に出ることもありません。セーブのファイルにROMは入っておらず（[[Saves|セーブ]]）、[[Anonymous_statistics|匿名の統計]]はROMもそのハッシュも送りません。

## 歴史

- {{v|0.1.0}}：北米版Cybeast Gregar。
- {{v|0.6.0}}：北米版エグゼ5 Team Colonel（任意）。
- {{v|0.11.0}}：PC、Mac、スマートフォンでROMの画面がファイルを受け取る。
- {{v|0.20.0}}：北米版エグゼ4 Red Sun（任意）。
- {{v|0.24.1}}：New 3DSが追加の2本を両方読む。それまではどちらか1本。
- {{v|0.27.0}}：パソコン、PortMaster携帯機、ゲーム機でZIP内の.gbaに対応。
- {{v|0.29.0}}：ブラウザもZIPに対応。New 3DSでは追加のROMもZIPから読み込みます。

## 関連項目

- [[Troubleshooting|困ったときは]]：ROMが見つからない、受け付けられないとき
- [[Engine|エンジン]]：ROMからゲームを動かすしくみ
