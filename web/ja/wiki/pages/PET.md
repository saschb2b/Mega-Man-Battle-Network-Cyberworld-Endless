---
title: PET
summary: ランの中のPETはエグゼ6のもの。STARTで開くメニューは2列に並べなおされ、Save、E-Mail、KeyItem、Library、Forms、Colours、NaviLog、Optionsにランのための役目がある。
categories: PET
sources: docs/game/pet.md, docs/game/pet-menu.md, docs/GUIDE.md, docs/game/meta/library.md, docs/game/meta/forms-screen.md, docs/game/looks.md, docs/game/looks-earning.md, docs/game/meta/rumors.md, docs/game/meta/compression-codes.md, docs/game/meta/achievements.md, docs/game/fidelity.md
redirects: PET_menu, Start_menu, E-Mail, KeyItem
image: shots/pet-menu-30.png
caption: 暗くなったレイヤーの上のメニュー。2列で、Saveの下にEXIT
infobox:
  種類: メニュー
  開き方: マップ上でSTART
  項目: 11とEXIT
  エグゼ6のまま: ChipFolder、SubChip、MegaMan、E-MailとKeyItemの画面
  ランのもの: Library、Forms、Colours、NaviLog、Options、Save
  2列になったのは: {{v|0.24.0}}
---
**PET**は熱斗の端末で、エグゼ6と同じくマップ上のSTARTで開きます。[[Run|ラン]]はエグゼ6の項目と画面をそのまま使い、エグゼ6がグレーにしている項目や、ランでは使い道のない項目に、ランのための役目を持たせています。メニューの文字は、北米版のROMでは英語、日本版のROMでは日本語です。

| 項目 | ランでは |
| --- | --- |
| ChipFolder、SubChip、MegaMan | エグゼ6のまま（[[Folder|フォルダ]]、[[MegaMan|ロックマン]]） |
| Library | ランの画面。ゲームごとのページ（[[Library|ライブラリ]]） |
| Forms | ランのクロス（クロス選択に出す5つの印つき）とソウル（[[Forms|フォーム]]） |
| Colours | ロックマンの見た目（[[Colours|ロックマンのカラー]]） |
| NaviLog | プロフィールのエンブレムと、保存したバトルの動画（[[Navi_Log|ナビログ]]、[[Replays|リプレイ]]） |
| E-Mail | エグゼ6の画面に、研究室からのメール |
| KeyItem | エグゼ6の画面に、ランのアイテムとプロフィールのアイテム |
| Options | このゲームの[[Options|オプション]]。エグゼ6ではCommがある行 |
| Save | ロックマンが立っている場所でランをセーブ |
| PLACE | エリアとレイヤー（"JudgeTree 14"） |

## スタートメニュー

エグゼ6のメニューは、EXITまで8行の1列です。ランにはもっと行が必要だったので、エグゼ6のメニューを、エグゼ6自身の部品（ボタン、ラベル、アイコン、パネル、PLACE、EXIT）で2列のグリッドに並べなおしました。うしろには、STARTを押したときのフィールドが、エグゼ6のPETと同じ暗さで見えます。HP、ゼニー、バグのかけらは、グリッドの下の1本の帯にまとまっています。

| 左 | 右 |
| --- | --- |
| ChipFolder | NaviLog |
| SubChip | E-Mail |
| Library | KeyItem |
| MegaMan | Options |
| Forms | Save |
| Colours | EXIT |

エグゼ6のリストを左の列、次に右の列へと折りたたんでいるので、ChipFolderから数えたエグゼ6の押す回数は、上からも下からも変わりません。下に3回でMegaMan、上に1回でSaveのままです。

- 上と下は、折りたたんだリストを進み、端でつながります。EXITは、エグゼ6の列と同じく、その輪の外です。
- 左と右は、となりの列の同じ行へ。Coloursと右の列からの右はEXITへ。
- Aで項目を開きます。EXITの上なら閉じます。BとSTARTも閉じます。
- STARTで開くと、カーソルはいつもChipFolder。画面から出ると、メニューはその項目にもどります。

下ではエグゼ6のメニューが動いているので、ChipFolder、SubChip、MegaMan、E-Mail、KeyItemは、音も切りかわりもエグゼ6のとおりに開きます。[[Net_Square|ネットスクエア]]では、メニューはエグゼ6のままです。

## Save

![SaveはPET自身のメッセージで終わる](shots/pet-save.png)

SaveはPETを閉じ、レイヤーに着いたときと同じように、ロックマンが立っている場所でランをセーブします。PETのメッセージは "Run saved."。そのあとの終了の確認にも、セーブした場所でセーブ済みと出ます。最初のレイヤーの前の町では、まだセーブするランがないので、そう知らせるだけです。ランのほかのセーブは[[Saves|セーブ]]へ。

## E-Mail

![Dive report、Records、会ったガーディアンごとのメール](shots/pet-mail.png)

パパの研究室はダイブを見守っていて、そのメールがエグゼ6のリストの先頭に並びます。

| メール | 差出人 | 中身 |
| --- | --- | --- |
| Dive report | パパ | レイヤー、幕、エリア。この先のガーディアン（ロックマンが知っている範囲で）。ScrtData。フォルダ、クロスとその弱点、脅威度、入れた助っ人。レイヤーごとに書きなおされる |
| Records | パパ | これまでに会ったガーディアンごとのロックマンの勝ち負け。ナビコードを持っている相手には "code"。会った人数、最高到達レイヤー、巣で勝った回数 |
| Compression | パパ | これまでに入力した圧縮コード。1行にひとつ、プログラムと10個のボタン。最初のコードを入力してから |
| Endless Net | NetBBS | ネットについてのネットナビたちの書きこみ。深く進むほど増える。ロック中の[[Starting_folders|初期フォルダ]]の開き方が書かれることも（[[Rumors|うわさ]]） |
| The new PET | 科学省 | [[SciLab's_keynote|科学省の発表会]]。手紙を閉じると始まる。最初のランが終わってから |
| Colors | パパ | ロックマンの色を変える場所と、アスタランドでも売っていること。Classic以外のパレットを初めて手に入れてから |
| Battle Lab | パパ | 研究室のナビが熱斗のHPにいること。[[Battle_Lab|バトルラボ]]が来てから |
| ガーディアンの名前 | パパ | そのガーディアンについてのロックマンのバトルデータ。レイヤーの最初に聞いた注意と同じもの。戦ったことのあるガーディアンごとに1通 |

初めて戦ったガーディアンのデータは次のレイヤーで届き、ロックマンが知らせます（"Mail from Dad, Lan!"）。新しいランには、これまでのガーディアンのメールが最初のレイヤーで全部入っています。

## KeyItem

エグゼ6のリストに、ランのアイテム（ScrtData：3つで金色のゲートが開く）と、プロフィールのアイテムが並びます。

| アイテム | 持っている条件 | 書いてあること |
| --- | --- | --- |
| NaviCode | 同じガーディアンを2回デリートしてから | だれのコードを持っているか。それぞれがそのゲートを開くこと |
| DarkPass | シークレットエリアをクリアしてから | ウラインターネットへの闇の道が開いていること |
| LibCard | いつも | ライブラリのチップ数と、このレイヤーの金庫が何枚で開くか |
| Jukebox | いつも | Aで[[Jukebox|ジュークボックス]]を開く |
| LabPass | バトルラボが来てから | バトルデータがそろったウイルスの種類の数 |
| BtlrCard | 最初の[[Virus_Battler|ウイルスバトラー]]からもらってから | エグゼ6のままの文。Aでエグゼ6のVIRUS LISTを開く |
| スピン | 見つけたもの。1ランに1つ | エグゼ6のままの文。その色の[[NaviCust|ナビカス]]のプログラムをLとRで回せる |

## Library、Forms、Colours、Options

この4つの行は、止めたPETの上に、このゲームの画面を開きます。BかSTARTで、カーソルがその行にあるメニューにもどります。

- **Library**：エグゼ6、エグゼ5、エグゼ4のページがあるチップのライブラリ。エグゼ6のライブラリ画面のかわりです。
- **Forms**：ランのクロスを、フォルダ編集の2つのウィンドウに並べます。クロス選択に出す5つと、ひかえ。Aで入れかえ、コストはありません。ランのソウルは、それぞれが使うチップの種類と一緒に並びます。
- **Colours**：ロックマンの見た目。素の体の3つのチャンネルを、プロフィールが持っているパレットの色でぬります。
- **Options**：Commの行にあります。エグゼ6のCommは通信ケーブルの画面を開きますが、ランでは使いません。Optionsの文字は、エグゼ6自身のラベルの文字を、プレイヤーのROMから読んで組んでいます。

## 2画面目では

メニューが開いているあいだ、[[Second_screen|2画面目]]はホームのパネルを暗くしてACCESSINGの帯を出します。PETの各画面にも、それぞれのパネルがあります。フォルダ全体、ライブラリのカーソルの下のチップ、メールの差出人。

## 歴史

- {{v|0.8.0}}：エンドレスネットBBSのメール。
- {{v|0.14.1}}：KeyItemにジュークボックス。
- {{v|0.21.0}}：Libraryの行が、ランのライブラリを開く。
- {{v|0.24.0}}：メニューが2列に。FormsとColoursが加わる。
- {{v|0.29.0}}：ChipFolderのとなりに[[Navi_Log|ナビログ]]。

## ギャラリー

![パパのメール「Records」](shots/pet-records.png)
![New 3DSの2画面でのスタートメニュー](shots/3ds-start-menu.png)
