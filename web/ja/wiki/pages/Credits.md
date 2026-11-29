---
title: クレジット
summary: Cyberworld Endlessで、だれが権利を持ち、だれが何を作ったか。カプコンのゲーム、MITライセンスのこのプロジェクトのコード、mGBA、SDL2、そのほか頼っているものと、それぞれのライセンス。
categories: Project
sources: LICENSE, README.md, docs/code/third-party.md, docs/code/platforms.md, docs/game/fidelity.md, docs/research/sources.md, web/index.html
redirects: Licence, License
---
**クレジット**は、このゲームが動かしているゲームから始まります。ロックマンエグゼ（Mega Man Battle Network）© CAPCOM。Cyberworld Endlessは非公式のファンプロジェクトで、カプコンとは関係がなく、承認も受けていません。ゲームのデータは入っていません。プレイヤーが目にするエグゼ6、5、4のバトル、チップ、スプライト、曲、セリフは、どれもそのプレイヤー自身の[[ROMs|ROM]]から、ゲームが動くときに出てくるものです。このサイトの画像は、プレイヤーのROMで動いているゲームのスクリーンショットです。

## このゲーム

Cyberworld Endlessを作ったのはSaschb2b（Sascha Becker）です：エンジン、マップの生成、ラン、登場人物のセリフ、サイト、このウィキ。コードはMITライセンスで、© 2026 Sascha Becker。ソースは[GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless)にあり、無料です。

## 頼っているもの

| 作品 | 作者 | ライセンス | 使いみち |
| --- | --- | --- | --- |
| [mGBA](https://mgba.io) 0.10.5 | Vicki PfauとmGBAのコントリビューター | MPL-2.0 | ゲームのコードを動かすGBAコア（[[Engine|エンジン]]）。ライセンスはすべてのビルドに同梱 |
| gpSP（libretro） | ExophaseとgpSPのコントリビューター | GPL-2.0 | [[PSP]]版だけのGBAコア。そのためPSP版はGPLの条件で配布しています |
| [SDL2](https://libsdl.org) | Sam LantingaとSDLのコントリビューター | zlib | すべての機種での画面、音、入力 |
| [Monocypher](https://monocypher.org) 4.0.2 | Loup Vaillant | CC0-1.0（またはBSD-2-Clause） | コードで送るセーブの暗号化（[[Saves]]） |
| Pixelify Sans、Silkscreen | それぞれのプロジェクトの作者 | SIL Open Font License 1.1 | サイトとこのウィキの文字 |
| 「UI Success Chime」 | SoundShelfStudio（Pixabay） | Pixabay Content License | 起動時のチャイムの2つの音 |

ゲーム機向けのビルドは、それぞれの機種の自作ソフト用ツールチェーン（3DSとSwitchはdevkitPro、VitaSDK、pspdev、OpenOrbis、PS5のネイティブアプリ用テンプレート）で作り、libcurlやmbedTLSなどのライブラリをリンクしています。ダウンロードしたファイルの`licenses`フォルダに、リンクしているもののライセンスが入っています。

エンジンが自分の画面に描く文字は、このプロジェクトのために作ったドット文字です。エグゼ6の文字が出る画面では、ROMから読んでいます。

## 調査

ファルザー版の[bn6f逆アセンブル](https://github.com/dism-exe/bn6f)は、ゲームのデータを知るうえで、かけがえのない地図でした。そのファイルは、ひとつも含まれていません。原作が何を持ち、どう動くかについての記述は、ゲームそのものと、コミュニティの資料（まずThe Rockman EXE Zoneのウィキ）で確かめています。原作を開発者よりよく知るプレイヤーが、どのテストも見つけなかった不具合を見つけてくれました。その報告は、プロジェクトの資料に名前を添えて記録しています。

## トレーラーの音楽

トレーラーの曲はオリジナルです。エグゼの曲の作りにならって書いたもので、音は借りていません。ゲームの中の曲は、すべてROMのものです。

## 関連項目

- [[Fidelity|原作との関係]]：ゲームのどの部分がだれのものか。
- [[Building|ビルド]]：ソース。
- [[Community|コミュニティ]]：お礼を言う場所、不具合を伝える場所。
