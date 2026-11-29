---
title: Discordのステータス
summary: Windows、Linux、macOSで、同じパソコンでDiscordアプリを開いていると、Discordのフレンドに、Cyberworld Endlessを遊んでいることとランの進み具合が見えます。Optionsでオフにできます。
categories: Setup, Options
sources: docs/GUIDE.md, docs/engine/discord.md, docs/code/discord.md, src/discord/discord_text.c
image: shots/options-discord.png
caption: OptionsのGameページにあるDiscordの行
infobox:
  対応機種: [[Windows]]、[[Linux]]、[[macOS]]
  必要なもの: 同じパソコンで開いているDiscordアプリ
  やりとりの相手: そのアプリだけ。サーバーとは通信しません
  初期状態: オン
  オフにする: [[Options|Options]] › Game › Discord
  登場: {{v|0.23.0}}
---
**Discordのステータス**は、プレイヤーがCyberworld Endlessを遊んでいることと、[[Run|ラン]]がどこまで進んだかを、Discordのフレンドに見せる機能です。プレイヤーのプロフィールとメンバーリストに表示されます。Windows、Linux、macOSで、同じパソコンでDiscordアプリを開いているあいだ働き、[[Options|Options]]の**Discord**の行でオフにできます。

## フレンドに見えるもの

表示は、ゲーム内の文章と同じく英語です。

| プレイヤーがいる場所 | Discordの表示 |
| --- | --- |
| [[Layers|レイヤー]] | **Layer 14 · Sky Area**（短いネットでは**Layer 7 of 10**）と、**Exploring**（探索中）、**Busting viruses**（ウイルスとバトル中）、**Fighting ElecMan**（ガーディアン戦）、**Dueling ProtoMan**（ブルースとの勝負）のどれか。ランに[[Threat|脅威度]]があればそれも |
| 幕のあいだの[[Home|家]] | **Home · layer 4 next**と、町の名前か**Lan's HP** |
| [[Net_Square|ネットスクエア]] | **In the Net Square**と、**Online**か**NetBattling** |
| タイトル、ランの準備、ランのまとめ | **On the title screen**、**Setting up a run**、**Run over on layer 14**、**Won the run on layer 10** |

これに加えて、今回のセッションで遊んだ時間、画像のツールチップにプレイヤーの最高レイヤーとランの数、そしてフレンド向けの**Get Cyberworld Endless**ボタンが付きます。

## やりとりの相手

ゲームがやりとりするのは、同じパソコンのDiscordアプリだけです。アプリのローカルのパイプを使い、ゲーム自身のサーバーとは通信しません。アカウントもライブラリも要らず、ゲームからのネットワークへのリクエストもありません。Discordは受け取った内容を、Discord自身の**アクティビティのプライバシー**（Activity Privacy）の設定にしたがって表示するので、そちらのスイッチでも隠せます。

Discordが閉じているときは何も表示されず、ゲームが待たされることもありません。ゲームは20秒ごとにDiscordを探し直します。Flatpak版は、通常のDiscordアプリにもFlatpak版のDiscordにも届きます。

## オフにする

OptionsのGameページの**Discord**で、オフにしたりオンに戻したりできます（`settings.ini`の`discord = off`）。オフにすると、表示はすぐに消えます。

![オフにした行](shots/options-discord-off.png)

## ほかの機種

携帯ゲーム機、家庭用ゲーム機、スマホやタブレット、ブラウザ版には、となりにDiscordがないので、Optionsにこの行はありません。

## 歴史

- {{v|0.23.0}}：Windows、Linux、macOSでDiscordのステータスに対応。

## 関連項目

- [[Community|コミュニティ]]：プロジェクトのDiscordサーバーについて
- [[Anonymous_statistics|匿名の統計]]：ゲームが何を、どこへ送るか
