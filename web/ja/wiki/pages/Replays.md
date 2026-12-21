---
title: リプレイ
summary: バトルの結果画面で動画を保存する方法と、機種ごとの保存先。Androidでは結果画面を閉じる前に共有してください。
categories: Gameplay
sources: docs/GUIDE.md, docs/engine/emulation/battle-clips.md, docs/engine/nightly.md, docs/releases/v0.29.0.md, src/core/startup.c, src/core/start_switch.c, src/core/start_vita.c, src/core/start_ps4.c, src/core/backup.c, ios/Info.plist
redirects: Replay, Battle_clips, Battle_replays, Save_video
image: shots/ui-result.png
caption: 敗北後のRESULT画面に出る「Save video」
infobox:
  画面: RESULT
  操作: SELECT・Save video
  形式: ステレオ音声付きの`.mov`
  登場: {{v|0.29.0}}
---
**リプレイ**は、ラン中の[[Battles|バトル]]が終わったあと、勝っても負けても**RESULT**で保存できる動画です。[[Android]]では**結果画面を閉じる前に共有**してください。ほかの対応機種では、あとから`replays`フォルダの動画を開けます。

## Android

**SELECT**で**Save video**を選び、保存が終わったらもう一度**SELECT**を押します。すぐに送るならメッセージアプリ、あとで見たり送ったりするならストレージに保存できるアプリを選びます。共有をキャンセルしても、同じ結果画面からやり直せます。

**すでに結果画面を閉じた場合**も、動画はアプリ専用の`files/data/replays/`に残っています。ギャラリーやROMのフォルダには表示されず、ゲーム内からその動画を開いて共有することもできません。アプリをアンインストールすると、アプリ内の動画は消えます。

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
