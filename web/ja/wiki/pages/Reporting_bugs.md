---
title: バグ報告
summary: Cyberworld Endlessの不具合を報告する場所（GitHubのIssue）、フォームがたずねること、そして書き出したセーブとログがいちばん役に立つ理由。
categories: Project
sources: docs/GUIDE.md, .github/ISSUE_TEMPLATE/bug.yml, .github/ISSUE_TEMPLATE/config.yml, docs/project/discord.md, docs/engine/saves.md
redirects: Bug_reports
hatnote: ゲームが起動しない、ROMが断られる、というときは、先に[[Troubleshooting|困ったときは]]へ。
---
**バグ報告**は、プロジェクトの[GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose)のIssueで受けつけています。ゲームが固まった、落ちた、おかしな動きをした、というときです。不具合は直るまでGitHubで追いかけるので、そこに書いた報告はなくなりません。直ったものは、各リリースのノートに載ります。日本語でもかまいません。

## どこに書くか

| 伝えたいこと | 書く場所 |
| --- | --- |
| 不具合：フリーズ、クラッシュ、おかしな表示、もとのゲームとちがう動きをするチップやナビ | GitHubの[バグ報告のフォーム](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose) |
| アイデアや要望 | [DiscussionsのIdeas](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/categories/ideas)か、[Discord](https://discord.gg/mfZyWFvyfG)のideasフォーラム（どちらも英語） |
| セットアップ、ROM、操作についての質問 | まず[[Frequently_asked_questions|よくある質問]]。それから[DiscussionsのQ&A](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/categories/q-a)かDiscordのhelpフォーラム |
| このウィキのまちがい | サイドバーの**まちがいを報告** |

Discordで伝えた不具合も、なくなりはしません。まとめてIssueにし、もとの報告にはそのIssueのリンクを返しています。それでも、GitHubに直接書くのがいちばんの近道です。

## フォームがたずねること

フォームの項目は、あなたのランをもう一度遊ぶのに必要なものです。

| 項目 | 書くこと |
| --- | --- |
| Version | タイトル画面の左下に出ています |
| SystemとDevice | [[Installation|対応機種]]のどれか。PortMaster対応の携帯ゲーム機なら機種とファームウェア、スマホなら機種名、ブラウザならその名前 |
| Your ROMs | それぞれのROMの版。[[ROMs_screen|ROMの画面]]に出ている名前のとおりに：日本版か北米版か、[[Battle_Network_4|エグゼ4]]ならレッドサンかブルームーンか |
| Where were you? | バトル、ガーディアン戦、闇のレイヤー、トーナメント、レイヤーを歩いているとき、町や熱斗のHP、ネットスクエア、メニュー、タイトル |
| Layer and area | わかる範囲で、レイヤーの番号とエリアの名前 |
| What happened | 直前に何をしたか、ゲームがどうなったか：音楽が鳴ったまま固まった、画面が黒くなった、閉じた、おかしな表示になった |
| In a battle | 最後に使ったチップ、そのときの姿、フィールドにいた敵 |
| CONTINUEのあと | 毎回起きるか、ときどきか、その1回だけか |

## セーブ

セーブがあれば、開発者はあなたのランをそのまま読みこめます。これがいちばんの手がかりです。タイトルでL（キーボードはQ）を押して[[Saves|SAVES]]を開き、書き出してください。`cyberworld-endless.cwsave`をどこに置いたか、ゲームが教えてくれます。ブラウザでは、プレイのページのメニューの**バックアップを保存**です。Android、iPhone、iPadでは、同じファイルが、ゲームがコピーを置いているフォルダにすでにあります。GitHubがファイルを受けつけないときは、zipにしてください。

このファイルに入っているのは、ランとプロフィールだけです。ROMは入っていないので、共有しても安全です。ROMは、Issueにもほかの場所にも、絶対に添付しないでください。

## ログ

PortMaster対応の携帯ゲーム機では、`ports/cyberworld/log.txt`に前回の起動の出力が入っています。New 3DS、Switch、PS Vita、PSP、PS4、PS5では、ゲームのフォルダの、セーブの横に`log.txt`があります。起動するたびに書き直されるので、もう一度ゲームを始める前にコピーしてください。画面の写真や短い動画も、スクリーンショットと同じくらい役に立ちます。

## 関連項目

- [[Troubleshooting|困ったときは]]：起動時に出るメッセージとその意味。
- [[Community|コミュニティ]]：プレイヤーが話す場所。
