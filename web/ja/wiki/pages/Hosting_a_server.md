---
title: サーバーを立てる
summary: ネットスクエアはだれでも立てられます。サーバーは小さなプログラムひとつで、ROMも設定もいりません。LANパーティーなら自分のパソコンで、いつも開いているスクエアならドメインのあるサーバーで。
categories: Online
sources: docs/releases/v0.25.0.md, server/README.md, docs/GUIDE.md, docs/code/server.md, shared/online/README.md, deploy/selfhost/compose.yaml
redirects: Host_a_server, Self-hosting
hatnote: サーバーとは何か、何を残すかは[[Servers|サーバー]]へ。
infobox:
  種類: ガイド
  入手先: プロジェクトの[リリースページ](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest)にあるサーバーのダウンロード
  必要なもの: ROMは不要。Windows、Linux、macOSのパソコンか、Python 3.11。ブラウザ版と3DSから入るにはドメインとHTTPS
  ポート: TCP 8765。ネットバトルの入力用にUDP 8765も
  人数: 1チャンネル8人、初期設定で1サーバー64人
  登場: {{v|0.13.0}}。設定いらずは{{v|0.16.0}}から
---
**サーバーを立てる**と、自分の[[Net_Square|ネットスクエア]]が持てます。小さなプログラムひとつで、ROMも設定もいりません。どこまで届かせるかを選びます：自分のネットワーク、インターネットごしの友だち、いつも開いているドメインつきのサーバー。サーバーの画面と説明書は英語です。

## 必要なもの

サーバーはPythonで書かれた独立したプログラムで、ゲームを動かすことも、ROMを持つことも、セーブを見ることもありません。ゲームのリリースごとに、6つのアーカイブで配られます。

| アーカイブ | 動く環境 |
| --- | --- |
| `cyberworld-server-windows-x64.zip` | 64ビットのWindows 10、11 |
| `cyberworld-server-linux-x86_64.zip` | x86-64のLinux |
| `cyberworld-server-linux-arm64.zip` | ARM64のLinux（64ビットOSのRaspberry Piも） |
| `cyberworld-server-macos-arm64.zip` | AppleシリコンのMac |
| `cyberworld-server-macos-x86_64.zip` | IntelのMac |
| `cyberworld-server-python.zip` | そのほか、Python 3.11以降のある環境（`python3 cyberworld-server.pyz`） |

OSごとのアーカイブには、Pythonのインストールはいりません。サーバーとゲームは同じリリースでなければなりません。ゲームを更新したら、サーバーも更新します。

## 自分のネットワークで

LANパーティーや、同じWi-Fiにいる友だちと。

1. [最新のリリース](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest)から、自分のパソコン用のサーバーをダウンロードします。
2. 展開して`cyberworld-server`を起動します。Windowsでは`cyberworld-server.exe`をダブルクリックし、ファイアウォールの確認が出たら、プライベートネットワークで許可します。Macでは、確認できないダウンロードしたプログラムを最初はmacOSが止めます：**システム設定**、**プライバシーとセキュリティ**、**このまま開く**。
3. 起動すると、プレイヤーが入るアドレスが出ます。

```text
The Net Square "Cyberworld Endless" is open on port 8765.
Players give the Mr.Prog at the gate in Lan's HP, on this network:
  ws://192.168.1.20:8765
  ws://localhost:8765  (a game on this computer)
```

そのあと、それぞれのプレイヤーが、[[Lan's_HP|熱斗のHP]]のゲートのそばのプログラムくんに話しかけ、**ANOTHER SERVER**を選んでそのアドレスを入力します。`192.168.1.20`だけで足ります。あとは全員がゲートに乗るだけです。

遊んでいるあいだは起動したままにします。Ctrl+Cでスクエアが閉じます。サーバーが残すもの（鍵、バン、今週の掲示板）は、起動したフォルダの`server-data/`にあり、次の起動にも次のバージョンにも引きつがれます。このフォルダは取っておき、人には渡さないでください。

[[Browser|ブラウザ]]版は、この方法では入れません。HTTPSで配られるページからは、HTTPSのあるスクエアにしか届かないためです。ブラウザのプレイヤーがいるなら、下の最後の方法を使います。

## インターネットごしの友だちと

方法は2つ。どちらも専用のサーバーはいりません。

- **プライベートネットワーク**（[Tailscale](https://tailscale.com)や[ZeroTier](https://www.zerotier.com)など）：みんなで同じネットワークに入り、友だちはその中でのあなたのパソコンのアドレスを入力します。Tailscaleのアドレスは自分のネットワークとして扱われるので、アドレスだけでスクエアに届き、ルーターのポートを開ける必要もありません。
- **ポート転送**：ルーターでTCPの8765番と、ネットバトルの入力用にUDPの8765番を、サーバーを動かしているパソコンへ転送し、プレイヤーには`ws://あなたのグローバルIP:8765`を伝えます。この接続は暗号化されず、ブラウザのプレイヤーは使えません。いつも開いているスクエアにするなら、サーバーに置く方が向いています。

## サーバーに、ドメインつきで

いつも開いていて、ブラウザ版や[[New_3DS]]からも入れるスクエアにする方法です。必要なのは、Dockerの入ったLinuxサーバー（小さなVPSで足ります）、DNSがそのサーバーを指すドメインかサブドメイン、インターネットに開いた80番と443番のポート。ネットバトルの入力用にUDPの8765番も開けます（なければ入力はWebSocketだけを通ります）。サーバーの空のフォルダで：

```sh
curl -fsSLO https://raw.githubusercontent.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/main/deploy/selfhost/compose.yaml
echo "DOMAIN=square.example.com" > .env
docker compose up -d
```

プレイヤーはゲートで`square.example.com`と入力するだけです。`https://square.example.com/health`で、スクエアが動いているか確かめられます。Composeファイルは3つのコンテナを起動します：サーバー、毎日のバックアップ、そしてCaddy。CaddyはLet's EncryptからHTTPSの証明書を取り、更新し、アクセスログを残さないので、プレイヤーのアドレスはどこにも書かれません。

更新は`docker compose pull && docker compose up -d`。サーバーが残すものはボリュームに残ります。Composeを使わないなら、イメージだけ（`ghcr.io/saschb2b/cyberworld-server`）で、自分のネットワーク向けに暗号化なしのスクエアを8765番で動かせます。

## 設定

設定は何もいりません。変えたいときは、アーカイブの`server.example.ini`を`server.ini`としてサーバーの横にコピーし、書きかえて再起動します。Dockerでは、同じ名前を`.env`か環境変数に書きます。

| 設定 | 初期値 | 内容 |
| --- | --- | --- |
| `name`、`motd` | Cyberworld Endless、Welcome to the Net Square | スクエアの名前とあいさつ |
| `seed` | 120 | 別のスクエアに：広場の形とランドマーク、そのサーバーだけの今週の[[DeepNet|ディープネット]] |
| `port` | 8765 | TCPのポート |
| `capacity`、`player_cap` | 8、64 | 1チャンネルの人数と、スクエア全体の人数。チャンネルが埋まると次が開きます |
| `trading`、`arena` | オン | [[Trade_Central|トレードセンター]]と[[NetBattles|ネットバトル]] |
| `transfers`、`sync` | オン | コードで送る[[Saves|セーブ]]と、同期するセーブ |
| `origins` | プロジェクトのサイト | ゲームが入ってよいブラウザのページ |
| `maintenance` | 空 | 書いた1行でゲートがすべてのゲームを断り、プログラムくんがそれを読み上げます（`until 14:00 UTC`） |

自由入力の会話はオンにできません。スクエアの会話は決まったフレーズと[[Emotes|エモート]]だけで、そう設定されていないサーバーは起動しません。

## モデレーション

あなたのスクエアでは、あなたがルールを決めます。公式サーバーがそうしているように（[[Servers#Rules_and_moderation|ルールとモデレーション]]）、プレイヤーが読める場所に書いておきましょう。

モデレーションは、サーバーを動かしているパソコンでの、サーバー自身のコマンドラインで行います。外から入る方法はありません。`--admin list`で、いま接続している人が、あなたのサーバーでの公開IDで出ます。そのうえで：

| コマンド | 内容 |
| --- | --- |
| `mute`、`unmute` | フレーズとエモートを止めます。歩くこととカードは残ります |
| `kick`、`unkick` | 10分間、長くて7日間の退場 |
| `ban`、`unban` | 解除するまで入れません |
| `hide`、`unhide` | 今週の掲示板からダイブを外します |
| `forget` | 消してほしいというプレイヤーの求めに：トレード、掲示板、ログの記録を消します |

プレイヤーは、そのゲームがあなたのサーバーのために作った鍵でしか知られていないので、新しい鍵でバンをすり抜けることはできます。もっときびしく入場を決めたいスクエアのために、IDの`whitelist`があります。

## 残しておくもの

サーバーの状態のフォルダには、サーバーの秘密（`identity.key`）、モデレーション、掲示板が入っています。更新のときも取っておき、決して公開しないでください。秘密をなくすと、あなたのサーバーでの全員のIDが変わり、バンもプレイヤー自身のブロックも無効になり、今週のディープネットも別のものになります。ログは、サーバーが起動時と1時間ごとに、`server.ini`で決めた日数まで自分で削ります。`--backup DIR`で、状態を1日1回アーカイブできます。

## メモ

- 設定できること、動かせることのすべてと、公式サーバーの配備は、サーバーの説明書（英語）にあります：[Host your own Net Square](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/server/README.md#host-your-own-net-square)。
- ゲームとサーバーのあいだを流れるものは、メッセージごとに通信の仕様書（英語）にあります：[shared/online/README.md](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/shared/online/README.md)。
- サーバーの主には、どのサーバーにも見えるもの（[[Servers#What_a_server_keeps|サーバーが残すもの]]）が見え、だれがどの名前で来たかの記録を残すこともできます。何を残すかは、はっきり伝えましょう。
- 改造したゲームは、ちがうHPや深さを名乗れます。カードと掲示板は情報であって、証明ではありません。

## 歴史

- {{v|0.13.0}}：サーバーがゲームといっしょに、アーカイブとDockerのレシピで配られる。
- {{v|0.16.0}}：設定いらずに。設定なしで起動すると自分のアドレスを表示し、Composeファイルで、HTTPSつきのスクエアが3つのコマンドで立つ。サーバーのイメージがリリースごとに公開される。
- {{v|0.22.0}}：サーバーが、コードで送るセーブと同期するセーブを預かる。
- {{v|0.25.0}}：ネットバトルの入力用に、TCPに加えてUDPの8765番。
