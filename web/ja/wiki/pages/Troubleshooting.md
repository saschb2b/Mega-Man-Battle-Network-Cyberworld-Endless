---
title: 困ったときは
summary: Cyberworld EndlessがROMを見つけない・受けつけないとき、ボタン、映像、音、セーブが思ったとおりでないとき、アップデートに失敗したときの対処と、バグ報告に添えるもの。
categories: Setup
sources: docs/GUIDE.md, docs/engine/saves.md, docs/engine/updates.md, src/core/rom.c, src/launcher/launcher_text.c
hatnote: 機種ごとの手順は[[Installation|インストール]]へ。
---
**困ったときは**、このページで症状から探してください。このゲームでつまずきやすいところを、対処と、くわしい記事と一緒に並べています。ゲームのメッセージは英語のまま出るので、表でも英語のまま引いています。どれにも当てはまらないときは、最後に起動したときの出力がゲームのデータフォルダの`log.txt`にあります（PortMaster対応の携帯ゲーム機では`ports/cyberworld/log.txt`）。報告に添えてください。

## ROM

| 症状 | 対処 |
| --- | --- |
| "Put your Mega Man Battle Network 6: Cybeast Gregar ROM (USA or Japan) in ..." | ゲームがROMを見つけられませんでした。メッセージにあるフォルダ（PortMaster対応の携帯ゲーム機では`ports/cyberworld/rom/`）に`.gba`ファイルを置くか、[[ROMs_screen|ROMの画面]]を使ってください |
| "... is not a supported ROM"、またはスロットの"Not taken"と理由 | 別のゲーム、別のバージョン、別の地域のファイルです。使えるのは、日本版か北米版の、改造していないROMだけです：[[ROMs#What_is_refused|ROMの「断られるもの」]] |
| "... is not an 8 MB GBA ROM"、"changed: patched, trimmed or a bad dump" | パッチ、トリミング、圧縮がされているか、吸い出しに失敗したファイルです。パッチを当てずに、もう一度吸い出してください |
| "zipped: unzip it first" | スマートフォンやタブレットでは、先にROMのファイルを取り出してください。パソコン、ブラウザ、PortMaster携帯機、ゲーム機は.zipにも対応しています。 |
| ファイルを選ぶ画面が開かない（Steam Deckのゲームモード、`zenity`も`kdialog`もないLinux、Flatpak） | ファイルをダウンロードフォルダに置いてください。ROMの画面が数秒で見つけます |
| PLAYが出ない | 3本が必要です。BN5にはDS版（ツインリーダーズ または Double Team DS、.nds）、BN4にはレッドサンまたはブルームーン（.gba）を選んでください。[[ROMs]]で確認できます。 |
| 起動するとROMの画面に戻る | エグゼ6のROMが元の場所にないか、エグゼ5かエグゼ4のROMがなくなっています |

## ボタン

| 症状 | 対処 |
| --- | --- |
| コントローラーのボタンが逆になっている、または反応しない | [[Options]] › Game › Controls：**A and B**のプリセット、または独自の配置のコントローラーには**Set all**（[[Controls#The_controls_screen|操作設定の画面]]） |
| 十字キーでロックマンが動かない | 操作設定の画面の**D-PAD**が、4方向を順にたずねます |
| 割り当てを間違えて、元に戻せない | 操作設定の画面は、どんな設定でもコントローラー本来のA・B・十字キーとキーボードで操作できます。**Defaults**で、その入力機器が最初の状態に戻ります |
| 携帯ゲーム機でタッチのボタンがじゃまになる | Options › Game › **Touch controls** › **Off**（[[Controls#Touch_controls|タッチ操作]]） |
| 振動しない | Options › Audio › **Vibration**。Android、ブラウザ版、3DSはまだ振動に対応していません（[[Controls#Rumble_and_triggers|振動とトリガー]]） |
| SteamでDualSenseのトリガーがカチッとならない | ゲームのショートカットのSteam入力をオフにするか、Steamの外からゲームを起動してください |
| 早送りのボタンが何もしない | 早送りが動くのは戦いの外だけで、オンラインでは動かず、Optionsの行がOffのときも動きません（[[Fast_forward|早送り]]） |

## 映像と音

| 症状 | 対処 |
| --- | --- |
| 90、144、165 Hzの画面で動きがカクつく | Options › Display › **Smooth motion**（[[Display#Smooth_motion|画面のSmooth motion]]） |
| 映像が小さく、まわりの黒い帯が広い | Options › Display › **Scale**：**Fill**（[[Display#Scale|画面のScale]]） |
| 小さな画面で、映像のピクセルがぼやけて見える | **Scale**：**Integer** |
| 音楽がアドバンスドコレクションより明るく聞こえる | Options › Audio › **Sound**：**Soft**（[[Sound#The_filter|サウンドのフィルター]]） |
| まったく音が出ない | Options › Audio：**Music**と**Effects**が両方ともOffになっています |

## セーブとラン

| 症状 | 対処 |
| --- | --- |
| CONTINUEが、やめた場所より前から始まる | バトルや会話の最中の終了と、ソフトリセットは、何もセーブしません。ランは最後のチェックポイントから続きます（[[Saves#When_a_run_is_saved|ランがセーブされるとき]]） |
| スマートフォンやタブレットで、入れ直したらセーブが消えた | SAVESかROMの画面で、ROMを置いていたフォルダをもう一度選んでください。ゲームが自分のコピーを見つけて、そのセーブに戻すか聞いてきます（[[Saves#What_survives_an_uninstall|アンインストールしても残るもの]]） |
| インポートが断られる | ファイルがより新しいバージョンのものか、壊れているか、そのランにエグゼ5のROMが必要です。この端末のセーブは残っています（[[Saves#Import_and_Undo|インポートと元に戻す]]） |
| 間違ったセーブをインポートした | SAVESでSTART：**UNDO IMPORT** |
| "Not saving: savedata could not be put back." | インポートが途中で止まり、ゲームは、データフォルダで待っているセーブの上に新しいセーブを書かないようにしています。横にあるセーブは無事です。報告してください（[[Reporting_bugs|バグ報告]]） |
| ランをあきらめたい | `savedata/run.sav`を消してください。プロフィールは`profile.sav`に残ります |

## アップデートとオンライン

| 症状 | 対処 |
| --- | --- |
| タイトルに、あるバージョンが"was not installed"と出る | ダウンロードかインストーラーが失敗し、古いゲームはそのまま残っています。アップデートのボックスがもう一度たずね、Aでやり直せます（[[Updates#Safety|アップデートの安全]]） |
| アップデートのボックスがもう出てこない | そのバージョンにLaterを選んだからです。タイトルでSELECTを押すか、そこで開いたOptionsの**Update to**の行を選んでください |
| Discordに何も表示されない | 同じパソコンでDiscordのアプリが開いていて、そのActivity Privacyがオンである必要があります。ゲームは20秒ごとにDiscordを探します（[[Discord_presence|Discordのステータス]]） |
| ネットスクエアにつながらない、または接続が切れる | [[Net_Square|ネットスクエア]]と[[Servers|サーバー]]へ |

## 問題を報告する

GitHubのバグ報告のフォームは、3つのことをたずねます。バージョン（タイトルの左下のすみ）、機種、そしてセーブです。セーブは、タイトルの**SAVES › FILE › Export**で書き出せます（[[Saves#By_file|セーブをファイルで]]）。セーブがあれば、開発者が同じランを遊んで確かめられます。ROMは入っていません。ROMは決して添付しないでください。フォームと、ほかに役立つものは[[Reporting_bugs|バグ報告]]にあります。

## 関連項目

- [[Community|コミュニティ]]：ほかのプレイヤーにたずねる
