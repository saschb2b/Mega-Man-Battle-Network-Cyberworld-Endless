---
title: オプション
summary: OptionsはCyberworld Endlessのすべての設定を、Display、Audio、Gameの3ページにまとめた画面。タイトルのメニューからも、ラン中のPETのメニューからも開けます。このページは、各行と選択肢、くわしい説明のあるページの一覧です。
categories: Setup, Options
sources: docs/releases/v0.27.0.md, docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/code/core.md, docs/engine/settings-screens.md, src/core/options.c, src/core/options_text.c, src/core/display.c
redirects: Settings
image: shots/options.png
caption: タイトルの上に開いたOptions
infobox:
  開き方: タイトルのメニューのOPTIONS（Selectでも）、[[PET]]のメニューのOptions、タッチ操作のメニューのOPTIONS
  ページ: Display、Audio、Game
  表示する項目: 機種とプレイ状況によって変わる
  保存先: データフォルダの`settings.ini`
  登場: {{v|0.14.1}}
---
**オプション**（画面の表記は**Options**）は、ゲームの設定をまとめた画面です。どこにいてもボタンひとつで開けます。**Display**（画面）、**Audio**（サウンド）、**Game**（ゲーム）の3ページに、機種とプレイ状況に応じた項目が並びます。なお、行や選択肢の名前は英語です。

## 開き方

タイトルのメニューには、NEW GAMEとCONTINUEの下に**OPTIONS**の行があります。タイトルでSelectを押しても開きます。[[Run|ラン]]の中では、PETのメニュー（マップでStart）に**Options**があります。エグゼ6ではCommがある位置で、ランでは使われていなかった場所です。開いているあいだゲームは止まって待ち、BでPETの元の位置に戻ります。スマートフォンやタブレットでは、タッチ操作のメニューにも**OPTIONS**があります。

## 使い方

![Displayページ。行の説明の横でエグゼ6のバトルが流れる](clips/options-live.gif)

ページはリストの上に並ぶタブで、開いているページのタブが緑に光ります。**L**と**R**でとなりのページへ（ライブラリのページ送りと同じです）。タブをタップしても開きます。左右で行の値が変わり、その場で保存されます。Aでも値が変わるか、その行の画面が開きます。Bで閉じ、次に開くと前に閉じたページと行から始まります。リストの下の枠には、カーソルの下の行がいまの設定で何をするかが出ます。

**START**（またはSTART:DEFAULTをタップ）は、Yesと答えたあと、そのページの行を最初の状態に戻します。Fullscreen、Controls、Touch controls、Statistics、Updates、Discordは設定したままです。Gameページで戻るのはFast forward、Run、A's reach、Real-Op HUDです。

Displayページでは、説明の横でエグゼ6のバトルが流れます。そのバトルにはDisplayの設定がすべてそのままかかっていて、行を変えるとすぐに変わります（[[Display#The_scene_beside_the_lines|行の横のバトル]]）。

## Display

映像の見せ方です。それぞれの行は[[Display|画面]]のページで説明しています。

| 行 | 選択肢 | 最初の状態 | 表示される機種 |
| --- | --- | --- | --- |
| **Fullscreen** | On、Off | 前回のまま | [[Windows]]、[[macOS]]、[[Linux]] |
| **Scale** | Auto、Integer、Fill、Stretch | Auto | [[Browser|ブラウザ版]]以外のすべて |
| **Smooth motion** | On、Off | Off | [[New_3DS]]以外のすべて |
| **Colour correction** | Off、GBA、VBA、DS、PSP | Off | すべて |
| **Frame blending** | Off、Simple、Smart、LCD、LCD fast | Off | すべて |
| **LCD 3x** | On、Off | Off | New 3DS以外のすべて |
| **Depth lighting** | On、Off | Off | New 3DS、[[PS_Vita]]、[[PSP]]以外のすべて |
| **3D depth** | On、Off | On | New 3DS。Depth lightingの位置に出る |

## Audio

聞こえるものと、コントローラーが手に伝えるものです。最初の5行は[[Sound|サウンド]]、最後の2行は[[Controls#Rumble_and_triggers|振動とトリガー]]で説明しています。

| 行 | 選択肢 | 最初の状態 | 表示される機種 |
| --- | --- | --- | --- |
| **Music** | 10から1まで、Off | 10 | すべて |
| **Effects** | 10から1まで、Off | 10 | すべて |
| **Output** | Speakers、Headphones、Mono | Speakers | すべて |
| **Sound** | GBA、Soft、mGBA | GBA | すべて |
| **BN5 music** | DS、GBA | DS | 3本のROMの横に[[Sound#BN5's_music_from_the_GBA|GBA版のエグゼ5]]があるとき |
| **Vibration** | Strong、Medium、Weak、Off | Medium | コントローラーが振動できるところ |
| **Trigger effects** | On、Off | On | DualSenseを使っているあいだ |

## Game

そのほかの設定です。ボタン、ゲームの速さ、そしてゲームが送るもの・外に見せるもの。

| 行 | 選択肢 | 最初の状態 | 表示されるとき | 説明 |
| --- | --- | --- | --- | --- |
| **Update to**とバージョン | Aでアップデートの枠が開く | | タイトルで、新しいバージョンが見つかったあと | [[Updates]] |
| **Controls** | Aで操作設定の画面が開く | | New 3DS以外のすべて | [[Controls]] |
| **Touch controls** | Auto、Off | Auto | タッチ画面があるところ | [[Controls#Touch_controls|タッチ操作]] |
| **Fast forward** | 2x、3x、4x、Off | 3x | すべて | [[Fast_forward]] |
| **Run** | Hold B、Always | Hold B | すべて | [[Controls#Running|走る]] |
| **A's reach** | BN6、Wide | BN6 | すべて | [[Controls#A's_reach|Aの届く距離]] |
| **Real-Op HUD** | Detailed、Simple | Detailed | すべて | [[Link_Relay]] |
| **Saves** | AでSAVESを開く | | タイトル | [[Saves]] |
| **ROMs** | AでROM選択画面を開く | | 対応機種のタイトル | [[ROMs_screen]] |
| **Statistics** | On、Off。Aでもう一度たずねる | 最初の起動での答え | ゲームが統計を送れるところ | [[Anonymous_statistics]] |
| **Updates** | On、Off | On | ゲームが新しいバージョンを確かめるところ | [[Updates#Turning_the_look_off|確認を切る]] |
| **Discord** | On、Off | On | Windows、macOS、Linux | [[Discord_presence]] |
| **Return to title** | Aでたずねてから、ランを離れる | | ランの中 | 下の節 |

### Return to title

ランの中では、Gameページの最後に**Return to title**（タイトルに戻る）があります。まず確認をたずね、ランがどこでセーブされるかを伝えます（ロックマンが自由に動けるときは、終了のときと同じく、立っているその場所）。そのあとタイトルのメニューが出ます。**CONTINUE**でそこからランを再開でき、SAVESとROMの画面もボタンひとつです（[[Saves#When_a_run_is_saved|ランがセーブされるとき]]）。[[Net_Square|ネットスクエア]]には、代わりに専用のLeaveがあります。

## ファイル

どの行も、データフォルダ（[[Saves#Where_saves_are_kept|セーブの場所]]）の`settings.ini`の1行でもあります。このファイルは最初の起動で作られ、行ごとにコメントがつき、起動のたびに読まれます。Optionsに行がなく、ファイルにだけある設定もいくつかあります。

| `settings.ini`の行 | 設定するもの |
| --- | --- |
| `low_pass = 60` | SoundがmGBAのときの、mGBAのAudio Filterの強さ。5から95（[[Sound#The_filter|フィルター]]） |
| `fast_music = off` | 早送り中、音楽もゲームと一緒に速くする |
| `frame_log = on` | フレームの時間を1秒に1行、`log.txt`に書く。報告用（[[Troubleshooting]]） |

設定は端末ごとのものです。セーブのファイルには、どれも入りません。

## 歴史

- {{v|0.14.1}}：PETの見た目のOptions。ScaleのFillとStretch、SoundのSoft。
- {{v|0.15.0}}：MusicとEffects。
- {{v|0.15.1}}：Fast forward。
- {{v|0.16.0}}：VibrationとTrigger effects。
- {{v|0.19.0}}：Colour correction、Frame blending、LCD 3x。MusicとEffectsが10段階に。Output。
- {{v|0.21.1}}：Depth lighting。
- {{v|0.22.0}}：Updates、New 3DSの3D depth。
- {{v|0.22.1}}：Return to title。
- {{v|0.23.0}}：Discord。
- {{v|0.25.0}}：Run。ボタンを押さずにフィールドを走れるように。
- {{v|0.26.0}}：Aの届く距離をBN6とWideから選べるように。
- {{v|0.27.0}}：Real-Op HUDと、タイトルから開くGameページにSavesとROMsを追加。
- {{v|0.30.0}}：BN5 music。GBA版のエグゼ5があるときだけ。

## ギャラリー

![Displayページ](shots/options-display.png)
![Audioページ](shots/options-audio.png)
![タイトルから開いたGameページのSavesとROMs](shots/options-saves-roms.png)
![RunをAlwaysにしたところ](shots/options-run.png)
![PETのメニューのOptions](shots/pet-options.png)
![Return to titleはまず確認をたずねる](shots/options-return-ask.png)
