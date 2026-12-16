---
title: Cyberworld Endless
summary: Cyberworld Endlessは、プレイヤー自身のROMでロックマンエグゼ6を動かし、ランのたびに新しいネットを作るローグライク。ネットスクエアでオンラインにも対応。
categories: Project
sources: docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/releases/v0.22.0.md, README.md, docs/GUIDE.md, docs/game/fidelity.md, docs/code/platforms.md, CHANGELOG.md
redirects: Cyberworld, Mega_Man_Battle_Network_Cyberworld_Endless
hatnote: このページはゲーム全体についてです。1回のプレイの流れは[[Run|ラン]]、各機種への入れ方は[[Installation|インストール]]へ。
image: shots/title.png
caption: タイトル画面。「6」の位置に無限のマーク
infobox:
  開発: Saschb2b
  ジャンル: ローグライク
  動かすゲーム: 北米版エグゼ6『Mega Man Battle Network 6: Cybeast Gregar』（プレイヤー自身の[[ROMs|ROM]]）
  あれば使える: [[Battle_Network_5|エグゼ5（Double Team DS）]]と[[Battle_Network_4|エグゼ4（Red Sun または Blue Moon）]]の北米版
  エンジン: C11とSDL2、mGBAのコアを内蔵
  対応機種: [[Windows]]、[[macOS]]、[[Linux]]、[[Steam_Deck]]、[[Android]]、[[iPhone_and_iPad]]、[[PortMaster]]、[[New_3DS]]、[[Nintendo_Switch]]、[[PS_Vita]]、[[PSP]]、[[PS4]]、[[PS5]]、[[Browser]]
  最初のバージョン: {{v|0.1.0}}（2026年9月27日）
  最新バージョン: [{{version}}](site:versions/)（{{version_date}}）
  ライセンス: MIT（コード）、mGBAはMPL-2.0
  価格: 無料
---
**Cyberworld Endless**は、Saschb2bが作った、北米版ロックマンエグゼ6『Mega Man Battle Network 6: Cybeast Gregar』のローグライクです。内蔵のエミュレータでプレイヤー自身のROMからエグゼ6そのものを動かし、それを演出します。バトル、チップ、PET、ショップ、音楽は原作のもの。ロックマンが歩くネットは、[[Run|ラン]]のたびに1[[Layers|レイヤー]]ずつ新しく作られます。プレイヤー同士は[[Net_Square|ネットスクエア]]で出会えます。

プロジェクトのダウンロードにもページにも、カプコンのデータは入っていません。ROMがなければゲームは始まりません。必要なファイルとその確かめ方は[[ROMs]]へ。ゲーム内の文章は北米版の英語のままです。

## 物語

町の下に、新しいネットが開きました。エンドレスネットです。だれかがプラグインするたびに道が変わり、下へ続くだけで、中にあるものはすべて本物のネットのコピー。[[Guardians|ガーディアン]]もそうです。最初はパパから電話があり、そのあとは熱斗とロックマンが話しながら進みます。

## ゲームプレイ

![生成されたレイヤーを歩くロックマン](shots/net.png)

ランは熱斗の部屋のパソコンから始まり、[[Lan's_HP|熱斗のHP]]を通ってネットへ。レイヤーはどれもエグゼ6の[[Areas|エリア]]のどれかの様式で組まれ、その[[Viruses|ウイルス]]、[[Shops|ショップ]]、[[Mystery_Data|ミステリーデータ]]、そしてエグゼ6のマップにある[[Set_pieces|仕掛け]]が置かれます。3レイヤーごとにナビのアリーナ。倒されたガーディアンはガーディアンデータを残します：HPメモリ、そのナビのチップ、持っていれば[[Crosses|クロス]]、そして選べる[[NaviCust|ナビカス]]のプログラム。

3つの[[Acts|幕]]のそれぞれが終わると、ロックマンは[[Central_Town|セントラルタウン]]の[[Home|家]]に帰ります。町はランのことを覚えています。4つ目の行き先はレイヤー10の[[Nest|電脳獣の巣]]で、そのガーディアンを倒せばランは勝ち。短いネットで約1時間です。勝つと[[Endless_Net|エンドレスネット]]が開きます。ウラインターネットとグレイブヤードを抜けて電脳獣のすみかまで19レイヤー、そのあとはもっと手ごわくなってもう1周。

ロックマンが[[Deletion|デリート]]されるとランは終わります。[[Starting_folders|初期フォルダ]]や[[Forms|フォーム]]、[[Threat|脅威度]]など、ランをまたいで選べるものは[[Unlocks|開くもの]]にあります。[[Virus_Den|ウイルスの庭]]で育てた仲間は成長を引き継ぎます。覚えた姿を選び、VPチップでバトルに呼び出せます。

### イベント

ランにあるのは、レイヤーとガーディアンだけではありません。闇に落ちたレイヤーでの[[Liberation_Missions|リベレートミッション]]、[[Glitch_layer|グリッチレイヤー]]、道から外れたリングでの[[Tournament|トーナメント]]、[[Virus_Battler|ウイルスバトラー]]、[[Rival|ライバル]]との勝負。

### ほかのゲーム

北米版エグゼ5『Mega Man Battle Network 5: Double Team DS』をエグゼ6のROMの横に置くと、エグゼ5のエリア、ウイルス、チップ、ナビがそのタイルと音楽のままランに加わり、エグゼ6のエンジンで戦います。ランのフォームに、エグゼ5の[[Souls|ソウル]]を選ぶこともできます。北米版エグゼ4『Mega Man Battle Network 4: Red Sun』または『Blue Moon』も同じように、エグゼ4のエリア、ウイルス、チップ、ナビを加えます。それぞれのROMで加わるものは[[Battle_Network_5]]と[[Battle_Network_4]]へ。

## オンライン

熱斗のHPのゲートは[[Net_Square|ネットスクエア]]につながっています。サーバー上の広場で、1チャンネル8人まで。会話は決まったリストの[[Emotes|フレーズとエモート]]だけで、自由入力はありません。[[Trade_Central|トレードセンター]]ではあまったチップを1枚ずつ交換でき、[[NetBattles|ネットバトル]]はロールバックで動き、ほかのプレイヤーは観客席から観戦できます。毎週月曜には、各サーバーが全員に共通のネットを開きます。今週の[[DeepNet|ディープネット]]です。プレイヤーのROMでそこで何が開くかは、[[NetPass]]が示します。

スクエアでランが強くなることはありません。持ち帰れるのは、トレードしたチップだけです。[[Hosting_a_server|サーバーはだれでも立てられます]]。

## 対応機種

| 機種 | オンライン |
| --- | --- |
| [[Browser]]、[[Windows]]、[[macOS]]、[[Linux]]、[[Steam_Deck]] | すべて |
| [[Android]]、[[iPhone_and_iPad]] | すべて |
| [[PortMaster]]対応の携帯ゲーム機 | すべて |
| [[Nintendo_Switch]]、[[PS_Vita]]、[[PS4]]、[[PS5]]（カスタムファームウェア） | すべて |
| [[New_3DS]] | ネットバトル以外 |
| [[PSP]] | なし：エグゼ6のネットをオフラインで |

機種ごとの入れ方は[[Installation]]、ランをほかの機種へ移す方法は[[Saves]]へ。

## エグゼ6のものと、新しいもの

このプロジェクトでは、エグゼ6自身のコードとデータがROMから動くもの（バトル、カスタム画面、ショップ、曲）を「オリジナル」、エンジンがゲームの形式で作るもの（レイヤーのマップ）を「生成」、エグゼ6に使えるものがなくエンジンが自分で描くもの（ランの準備、ランのまとめ）を「追加」と呼びます。[[Fidelity]]に、ゲームの要素ごとの一覧があります。

## 開発

エンジンはC11とSDL2で書かれ、エグゼ6のコードは内蔵した[mGBA](https://mgba.io)のコアで動きます。書きかえるのはメモリ上のROMのコピーだけで、プレイヤーのファイルには触れません。ソースはMITライセンスで[GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless)にあります。ゲームの動かし方は[[Engine]]、ビルドの方法は[[Building]]へ。

ロックマンエグゼ（Mega Man Battle Network）© CAPCOM。Cyberworld Endlessは非公式のファンプロジェクトで、カプコンとは関係がなく、承認も受けていません。

## 歴史

- {{v|0.1.0}}：最初のバージョン。
- {{v|0.6.0}}：エグゼ5がランに加わる。
- {{v|0.13.0}}：ネットスクエア、このゲームのオンライン。
- {{v|0.15.0}}：リベレートミッション。
- {{v|0.20.0}}：エグゼ4がランに加わる。
- {{v|0.22.0}}：今週のディープネットに一緒に潜れるように。
- {{v|0.25.0}}：分岐をROUTEに集約。フォームと共有できるシードを追加。
- {{v|0.26.0}}：かつてのネットの伝説と最初の季節イベントが登場。
- {{v|0.27.0}}：リアルオペレーション、立体マップ、2タブのランまとめを追加。
- {{v|0.28.0}}：エリアごとに目印を追加。初対戦後にガーディアンと練習できるように。
- {{v|0.29.0}}：ウイルスの庭で仲間を育て、進化させてバトルに呼び出せるように。

すべてのリリースとそのノートは[更新履歴](site:versions/)にあります。

## ギャラリー

![ランは熱斗のパソコンから](shots/home-pc.png)
![スカイエリアの様式のレイヤー](clips/sky.gif)
![シーサイドエリアの出口を守るヒートマン](shots/heatman-29.png)
![ネットスクエアの案内表示](clips/square-29.png)
