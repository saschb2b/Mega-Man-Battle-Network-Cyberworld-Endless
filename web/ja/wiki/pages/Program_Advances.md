---
title: プログラムアドバンス
summary: ランのカスタム画面でできるプログラムアドバンス：エグゼ6のものはすべて、ROMがあればエグゼ5の14種類とエグゼ4の19種類すべて。
categories: Chips
sources: docs/GUIDE.md, docs/multirom/chip-registry.md, docs/multirom/chips-code.md, docs/multirom/bn4-chips.md, src/core/xchips_pas.c, src/core/xchips_pas_bn4.c, src/core/xchips_registry.c, src/core/xchips_registry_bn4.c, CHANGELOG.md
redirects: Program_Advance, PA
image: shots/folder-zcanon-advance.png
caption: Cannon A、B、CからGigaCan1へ
infobox:
  種類: 分類のページ
  エグゼ6: すべて
  エグゼ5: 20種類のうち14。All * ならもう1つ
  エグゼ4: 19種類すべて。DarkNeoはネットバトルだけ
  できる場所: エグゼ6のカスタム画面
---
**プログラムアドバンス**は、[[Run|ラン]]でもエグゼ6と同じようにできます。カスタム画面でレシピのチップを順に選べば、1つの攻撃になります。エグゼ6のリストはそのまま全部。[[Battle_Network_5|エグゼ5]]や[[Battle_Network_4|エグゼ4]]のROMを横に置くと、そのゲームのレシピがエグゼ6のリストに加わり、ランで手に入る[[Chips|チップ]]から同じ画面でできます。名前は、北米版のROMでゲームに出る英語で書いています。

レシピそのものは原作のものです。一覧は[The Rockman EXE Zoneのウィキ](https://www.therockmanexezone.com/wiki/)（英語）にあります。このページは、そのうちランでできるものを書きます。

## ランでは

プログラムアドバンスそのものは何も変えていません。変わるのは、そろう頻度です。フォルダはランがくれたチップでできていて、コードも出たままです（[[Chips#Codes|バトルチップのコード]]）。コードが続く3枚は、計画ではなく拾いものです。助けになるものが3つあります。

- [[Starting_folders|初期フォルダ]]の**Z-Canon**は、コードが続く3つのプログラムアドバンス（GigaCan1、WideBrn1、FlmHook1）とLifeSwordの3枚でできています。どのランでもプログラムアドバンスを1度使えば開きます。
- 助っ人の**All \***は、ランのチップをすべて `*` にします。チップを順に選べば、どれもできます（[[Unlocks]]）。
- レイヤーごとにナビが1人、エグゼ6のレシピを1つ教えてくれます。フォルダにあるチップに合わせたものです（[[Rumors]]）。

## ゲームごと

| ゲーム | 数 | ランでできる | できない |
| --- | --- | --- | --- |
| エグゼ6 | エグゼ6のリスト | すべて | なし。CrosOverにはエグゼ5のROMが必要（下） |
| エグゼ5 | 20 | 14 | 5。PileDrvrはAll \*のときだけ |
| エグゼ4 | 19 | 18 | なし。DarkNeoはネットバトルだけ |

### エグゼ6

エグゼ6のリストのレシピは、チップがあればどれもできます。1つだけ例外がありました。CrosOverはジャンゴのチップ3枚が必要で、ランでは手に入りません。エグゼ5のROMがあれば、ランのジャンゴのチップ（Django、そのSPとDS。どれもD）がエグゼ6のレシピに入り、CrosOverができます。

### エグゼ5

| プログラムアドバンス | 材料 | ランでは |
| --- | --- | --- |
| SuprSpr1〜3 | 同じ大きさのWideSht 3枚、コード続き | できる |
| ShakPar1〜3 | 同じ大きさのSpShake 3枚、コード続き | できる |
| CacDanc1〜3 | 同じ大きさのCactBal 3枚、コード続き | できる |
| InfVulc1 | Vulcan1 3枚、コード続き | できる |
| InfVulc2、InfVulc3 | Vulcan2かVulcan3を3枚 | できない：エグゼ6のVulcan2とVulcan3には、続く3つのコードがない |
| Boxer1〜3 | 同じ大きさのFireHit 3枚 | できない：同じ3枚はエグゼ6のFlmHookで、リストの先にある |
| BigNoise | Pulsar3 2枚と、シェードマンのSPかDS | できる |
| CsmoPris | Astroid3 2枚と、コスモマンのSPかDS | できる |
| WildBird | Katana1 2枚と、スワローマンのSPかDS | できる |
| Football | MrkCan2 2枚と、フットマンのSPかDS | できる |
| PileDrvr | GunDelS3 2枚と、ジャンゴのSPかDS | All \*のときだけ：同じコードがない |

エグゼ5とエグゼ6に同じ名前であるチップは、エグゼ6のチップで、コードもエグゼ6のものです。VulcanとFireHitの行ができないのはそのためです。

### エグゼ4

ランでは18種類ができます。17種類は、同じチップ3枚をコード続きで選ぶ、Red Sunのとおりのレシピです：HeatSprd（HeatShot、Heat-V、HeatSideのどれかを3枚、または1枚ずつ）、BubSprd（同じくBubbler、Bub-V、BublSide）、FlmCros1〜3（FlmLine）、PitRng1〜3（Boomer）、BstFang1〜3（TwnFng）、PitHoky1〜3（AirHoc）、MagShok1〜3（MagBolt）。P.Driverは、GunSol1、GunSol2、GunSol3をどれもGで。

闇のチップのプログラムアドバンスDarkNeo（[[DarkChips#Battle_Network_4|エグゼ4の闇のチップ]]）は、`*` のDrkLine、`*` のBugChain、FのBassかBassAnlyでできます。BugChainはランでは手に入りません。[[Net_Square|ネットスクエア]]が[[NetBattles|ネットバトル]]用に1枚貸してくれるので、できるのはそこだけです。

## 歴史

- {{v|0.12.0}}：エグゼ5のプログラムアドバンスが、エグゼ6のカスタム画面でできるように。
- {{v|0.21.0}}：エグゼ4の17種類。ランのジャンゴのチップでCrosOver。
- {{v|0.24.0}}：Z-Canonのフォルダを、3つのプログラムアドバンスを軸に組み直し。
- {{v|0.29.0}}：エグゼ4の残り2種類。P.Driverと、ネットバトルでのDarkNeo。

## ギャラリー

![エグゼ5のWildBird](shots/bn5-pa-wildbird.png)
![エグゼ4のHeatSprd](shots/bn4-pa-heatsprd.png)
