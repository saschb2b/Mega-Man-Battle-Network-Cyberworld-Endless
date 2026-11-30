---
title: ビルド
summary: Cyberworld Endlessをソースからビルドする方法。スクリプトはbuild.pyひとつ、機種ごとにDockerイメージがあり、コマンドごとに何ができるかをまとめます。
categories: Project
sources: docs/GUIDE.md, AGENTS.md, docs/code/platforms.md, docs/code/builds.md, build.py
redirects: Building_from_source
hatnote: このページは開発者向けです。遊ぶには[[Installation|インストール]]へ。
infobox:
  ソース: [GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless)
  言語: C11とSDL2
  ビルドスクリプト: `build.py`（Python 3）
  必要なもの: Docker。macOSとiOSにはXcodeの入ったMac
  ROMなしのテスト: `build.py test`
  ライセンス: MIT（[[Credits|クレジット]]）
---
**ビルド**に必要なのは、Python 3とDockerです。リポジトリの直下の`build.py`がすべての機種をビルドし、機種ごとのコンパイラとライブラリは、それぞれのDockerイメージに入っています。ソースにゲームのデータは入っていないので、ビルドしたものは[[ROMs|ROM]]を渡すまでゲームになりません。リポジトリの文書とコメントは英語です。

## はじめに

```
git clone https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless
cd Mega-Man-Battle-Network-Cyberworld-Endless
python3 build.py
python3 build.py test
python3 build.py run
```

`build.py`だけなら、このマシン用と64ビットARMの携帯ゲーム機用のバイナリをビルドします。`test`はユニットテストで、ROMはいりません。`run`はLinuxデスクトップ版をビルドしてウィンドウで動かします。ROMは`~/.cache/mmbn-ref/roms`（または`CYBERWORLD_ROM_DIR`で指定したフォルダ）から読み、セーブは`.build/desktop`に置きます。`serve`はサイトとブラウザ版をビルドして、`http://localhost:8080`で配信します。

## 機種ごと

| 機種 | コマンド | できるもの |
| --- | --- | --- |
| [[Linux]]、[[Steam_Deck]] | `build.py release`、`build.py flatpak` | AppImage、`.deb`、tar.gz。Flatpak |
| [[PortMaster]] | `build.py package` | PortMasterの形式のフォルダとそのzip |
| [[Windows]] | `build.py windows` | インストーラーとzip（MinGW-w64、NSIS） |
| [[macOS]] | `build.py macos` | `.dmg`。Macでのみ |
| [[Android]] | `build.py android` | APK（NDKとGradleはDockerの中） |
| [[iPhone_and_iPad]] | `build.py ios` | `.ipa`。Xcodeの入ったMacで |
| [[Browser]] | `build.py serve` | サイトとプレイのページ（Emscripten） |
| [[New_3DS]] | `build.py 3ds` | CIAと`.3dsx`（devkitARM） |
| [[Nintendo_Switch]] | `build.py switch` | `.nro`（devkitA64） |
| [[PS_Vita]] | `build.py vita` | VPK（VitaSDK） |
| [[PSP]] | `build.py psp` | EBOOT。コアはmGBAの代わりにgpSP |
| [[PS4]] | `build.py ps4` | PKG（OpenOrbis） |
| [[PS5]] | `build.py ps5` | アプリのフォルダをzipにしたもの |

[[Net_Square|ネットスクエア]]のサーバーは、同じリポジトリにある別のプログラムで、ROMはいりません。ビルド済みのものは[[Hosting_a_server|サーバーを立てる]]へ。

## チェック

GitHub Actionsが、警告をエラーとして各機種をビルドし、ROMのいらないテストをサニタイザーつきで走らせ、`build.py lint`でコードを基準と照らし合わせます。ゲームが必要なものは、開発者のマシンで行います：`build.py scenarios`は台本どおりにゲームを遊んで途中の状態を確かめ、`build.py tiles`はすべてのエリアのレイヤーを描き、`build.py shot`は画面なしでゲームを動かして台本どおりの画像を撮ります。

開発者が自分の環境でビルドしたゲームでは、Select+Rで開発用のメニューが開きます：ランダムバトルなし、デリートされない、敵を一撃で倒す、速度、次のレイヤーやガーディアンへのスキップ。リリース版のビルドには含まれません。

## ソースの決まり

- ROM、セーブ、取り出したアセット、逆アセンブルのファイルは、決してコミットしません。エンジンがゲームから作るテーブルは、数値だけです。
- 書きかえるのは、コアが持つメモリ上のROMのコピーだけです（[[Engine|エンジン]]）。プレイヤーのファイルには書きません。
- エグゼ6に画面があるものは、エグゼ6自身のコードで表示します（[[Fidelity|原作との関係]]）。
- リポジトリの直下の`AGENTS.md`が作業の手引きで、`docs/`が知識ベースです：エンジンがゲームを動かすしくみ、ROMのデータの場所とその見つけ方、各ファイルの中身。

## 関連項目

- [[Engine|エンジン]]：ゲームを動かすしくみ。
- [[Credits|クレジット]]：ビルドがリンクするもののライセンス。
