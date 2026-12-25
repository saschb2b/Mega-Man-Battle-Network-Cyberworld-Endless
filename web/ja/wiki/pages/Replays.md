---
title: リプレイ
summary: ナビログで保存したバトルを見返す方法、ほかのアプリで共有する方法、機種ごとの保存先を紹介します。
categories: Gameplay
sources: docs/GUIDE.md, docs/engine/emulation/battle-clips.md, docs/engine/nightly.md, docs/releases/v0.29.0.md, docs/releases/v0.29.1.md, src/core/replay_gallery.c, src/core/keymap.c, src/core/startup.c, src/core/start_switch.c, src/core/start_vita.c, src/core/start_ps4.c, src/core/backup.c, ios/Info.plist
redirects: Replay, Battle_clips, Battle_replays, Save_video
image: shots/navi-log-replays.png
caption: Replaysタブで敗北時の動画を選んだところ。この機種では「File」で保存先を確認できます。
infobox:
  画面: RESULT
  操作: SELECT・Save video
  形式: ステレオ音声付きの`.mov`
  登場: {{v|0.29.0}}
---
**リプレイ**は、ラン中の[[Battles|バトル]]が終わったあと、勝っても負けても**RESULT**で保存できる動画です。タイトルメニューかPETで**[[Navi_Log|ナビログ]]**を開き、**SELECT**を押すか**Replays**をタップします。ゲームを終了したあとでも見返せます。

## 再生と共有

動画は新しい順に並びます。十字キーで選び、どちらのタブでも**L**と**R**でページを切り替えます。キーボードの初期設定では**Q**と**E**がページ切り替え、**R**と**Backspace**が**SELECT**です。

サムネイルにカーソルを合わせて少し待つと、バトルの一部が無音で再生されます。マウスを合わせたり、別の動画をタップしたりしても選べます。**A**を押すか、選択中の動画をタップすると、最初から音声付きで再生されます。**A**で一時停止と再開、**B**で一覧の同じ動画に戻ります。

* **Android、iPhone、iPad、Mac** — 選んだ動画の横に**Share**が表示されたら、**START**を押してDiscordなどのアプリを選びます。キャンセルしても動画は残ります。
* **その他の機種** — **START**で**File**を開くと、フォルダとファイル名が表示されます。WindowsとLinuxでは**A**でパスをコピーして、動画を添付するときにファイル選択画面に貼り付けられます。

[[Android]]では、動画を受け取れるアプリがあるときだけ共有の操作が表示されます。**RESULT**でもう一度**SELECT**を押して、すぐに共有することもできます。動画はアプリ専用の`files/data/replays/`に残り、端末のギャラリーやROMのフォルダには表示されません。アンインストールする前に、共有でコピーを残してください。

**Replaysタブがない場合**、{{v|0.29.1}}のAndroid版ではRESULTを閉じる前にしか共有できません。すでに閉じた場合も、アプリを削除せずにReplaysタブのある版に更新すると、以前の動画を開けます。

## 動画の保存先

勝ったバトルは`win-`、負けたバトルは`loss-`で始まり、そのあとに日時が入る`.mov`ファイルです。開くと再生でき、メッセージにも添付できます。`replays`は`savedata`と同じ階層にあり、[[Saves|セーブデータのバックアップ]]に動画は含まれません。

| 機種 | 標準の保存先 |
| --- | --- |
| [[PortMaster]]搭載の携帯ゲーム機 | `ports/cyberworld/replays/` |
| [[iPhone_and_iPad]] | 「ファイル」→「このiPhone内」または「このiPad内」→ Cyberworld → replays |
| [[Windows]] | `%LOCALAPPDATA%\cyberworld-endless\replays\` |
| [[macOS]] | `~/Library/Application Support/cyberworld-endless/replays/` |
| [[Linux]] | `~/.local/share/cyberworld-endless/replays/` |
| Flatpak版（[[Steam_Deck]]を含む） | `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/replays/` |
| [[Nintendo_Switch]] | `sdmc:/switch/cyberworld-endless/replays/` |
| [[PS_Vita]] | `ux0:data/cyberworld-endless/replays/` |
| [[PS4]]・[[PS5]] | `/data/cyberworld-endless/replays/` |

ナイトリー版のフォルダ名は、PortMasterでは`cyberworld-nightly`、WindowsとLinuxでは`cyberworld-endless-nightly`です。`--data-dir`で保存先を指定した場合は、その中の`replays`を開きます。

## バトルを動画に残す

**RESULT**で**SELECT**を押して**Save video**を選びます。[[Deletion|ロックマンがデリートされたとき]]は、GAME OVERのあとの結果画面で保存します。RECORDSに進んでいても、RESULTに戻れば保存できます。操作名の隣には、現在の[[Controls|ボタンやキー]]が表示されます。

書き出しは**B**でキャンセルできます。結果画面を閉じるまではやり直せますが、保存せずに閉じると録画は消えます。動画が自動で送信されることはありません。

[[Browser|ブラウザー]]版、[[New_3DS]]版、[[PSP]]版にはSave videoがありません。[[Battle_Lab]]、[[Virus_Battler]]、オンラインの[[NetBattles]]でも動画は保存できません。
