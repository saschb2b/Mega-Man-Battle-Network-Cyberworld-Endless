---
title: 画面
summary: Cyberworld Endlessがゲームの240x160の映像をどう見せるか：拡大のしかた（Auto、Integer、Fill、Stretch）、フルスクリーン、Smooth motion、GBAの液晶の色とフレームブレンド、LCD 3x、Depth lighting、New 3DSの3D depth。
categories: Setup, Options
sources: docs/GUIDE.md, docs/engine/lcd.md, docs/engine/voxel.md, docs/engine/stereo.md, docs/engine/settings-screens.md, src/core/display.c, src/core/options_text.c
redirects: Screen
image: shots/options-display.png
caption: OptionsのDisplayページ
infobox:
  映像: 240x160、GBAのもの。毎秒60フレーム
  Scale: Auto（初期設定）、Integer、Fill、Stretch
  GBAの液晶: Colour correction、Frame blending、LCD 3x
  ライティング: Depth lighting。New 3DSでは3D depth
  設定する場所: [[Options]] › Display
---
**画面**の設定は、[[Options]]の最初のページ**Display**にあり、ゲームの映像の見せ方を決めます。映像はゲームボーイアドバンスのもので、240x160ピクセル、毎秒60フレーム。最初の状態では整数倍に拡大されるので、どのピクセルもくっきりと同じ大きさです。このページのほかの設定は、自分で入れるまですべて切ってあります。

## Scale

映像は整数倍で拡大されます。1280x960の画面なら5倍、1920x1080の画面なら6倍で、まわりは黒い余白です。整数倍では画面に入る大きさより4分の1以上小さくなってしまうときは、代わりに画面いっぱいに広げ、ピクセルのふちが少しだけやわらかくなります。640x480の画面なら、480x320ではなく640x427です。これが初期設定の**Auto**です。**Scale**の行にはほかの方法もあり、変えるとすぐに反映され、保存されます。

| Scale | 映像 | `settings.ini` |
| --- | --- | --- |
| **Auto** | 整数倍。小さい画面ではいっぱいに広げる | `screen = auto` |
| **Integer** | どこでも整数倍。どのピクセルも同じ大きさ | `screen = whole`または`integer` |
| **Fill** | 形を保ったまま、画面に入るかぎり大きく。横長の画面では画面の高さいっぱい：1920x1080の画面なら、1440x960ではなく1620x1080 | `screen = fill` |
| **Stretch** | 画面全体。余白なし。映像はGBAの3:2から画面の形に引きのばされる：16:9の画面では、ゲームが描いたものより約5分の1横に広い | `screen = stretch` |

Stretchが初期設定になることはありません。選ぶのはプレイヤーだけです。PCでは、ウィンドウの大きさを変えても同じ決まりで映ります。

### 縦持ちのスマートフォン

![縦に持ったスマートフォン。映像は画面の幅いっぱい](shots/phone-upright.png)

縦に持ったスマートフォンでは、映像がタッチ操作の上に、画面の幅いっぱいに映ります。Autoが小さい画面を埋めるのと同じやり方で（幅1080のスマートフォンなら、960x640ではなく1080x720）、タッチ操作のボタンが大きさを保てるかぎりそうなります。Integerなら、ここでも整数倍のままです。横持ちでは、映像はボタンの横で整数倍のまま。タッチ操作が出ているあいだはその場所が確保されるので、FillとStretchが画面全体を使うのは、ボタンが消えてから（コントローラーを手にしているとき）です。

### New 3DS

[[New_3DS]]の上画面は400x240で、整数倍は1倍しかありません。初期設定では画面の高さいっぱい、1.5倍で映ります（Fill）。Integerなら1倍、Stretchなら上画面の幅いっぱいです。

### ブラウザ版

[[Browser|ブラウザ版]]のプレイヤーは、ウィンドウに入るいちばん大きな整数倍に自分で映像を合わせます。Scaleの行はありません。

## Fullscreen

PCでは、**Fullscreen**でゲームが枠なしの全画面になります。F11やAlt+Enterと同じです。次に起動したときは、前回のままで開きます（`fullscreen = on`または`off`。コマンドラインの`--fullscreen`と`--window`が優先）。

## Smooth motion

ゲームはGBAと同じ毎秒60フレームで動きます。60Hzや120Hzの画面は、どのフレームも同じ時間だけ映します。90、144、165Hzの画面（Steam Deck OLED、多くのPCモニター）では、フレームが1リフレッシュ分と2リフレッシュ分で交互に映り、動きがわずかにカクついて見えます。**Smooth motion**は、リフレッシュのたびに最新の2フレームを混ぜます。動きは均一になり、少しぼやけ、1フレーム遅れます（`smooth_motion = on`）。ブラウザ版のプレイヤーのメニューにも同じ設定があり、両者はそろって変わります。60Hzか120Hzの画面、またはゲームに合わせて動く画面（FreeSync、G-Sync）には必要ありません。New 3DSにこの行はありません。その画面はGBAと同じペースで動くからです。

## GBAの液晶

![色のプロファイルを並べたところ](shots/gba-profiles.png)

GBA本体の液晶は、いまの画面よりもゲームを暗く、やわらかく映し、フレームは次のフレームへにじむように消えていきました。3つの行でそれを再現できます。やり方は、RetroArchのmGBAコアとそのシェーダーと同じです。

| 行 | 選択肢 | 見え方 | `settings.ini` |
| --- | --- | --- | --- |
| **Colour correction** | **GBA** | mGBAのColor Correction：GBAの液晶の、暗めでやわらかい色 | `colour_correction = gba` |
| | **VBA** | VisualBoyAdvanceが見せていたGBAの色。中間の明るさがさらに暗い | `vba` |
| | **DS** | 初代DSの画面で見たゲーム：白が暗めで、色がやわらかい | `nds` |
| | **PSP** | PSP-1000や2000の画面：ゲーム本来と同じ明るさで、赤と緑があたたかい | `psp` |
| **Frame blending** | **Simple** | mGBAのInterframe Blending：各フレームを前のフレームと半分ずつ混ぜる | `interframe_blending = simple` |
| | **Smart** | 同じことを、ピクセルがちらつくところだけで | `smart` |
| | **LCD** | mGBAのLCD ghosting：各フレームが次の4フレームにかけて消えていく | `lcd_ghosting` |
| | **LCD fast** | より軽く、尾が長いもの | `lcd_ghosting_fast` |
| **LCD 3x** | **On** | RetroArchのlcd3xシェーダー：ピクセルごとに赤・緑・青の縞、行ごとに暗い線が1本入り、映像は少し暗くなる。3倍以上で映すときがいちばんきれい。New 3DSにはない | `lcd3x = on` |

VBA、DS、PSPは、libretroの携帯機用カラーシェーダーをRetroArchと同じように使っています。Colour correctionは、ゲームの画面にあるものすべてを変えます。マップも、このゲーム自身のPETの画面も、ゲームの映像と一緒に変わるので、Optionsでは選んだそばから確かめられます。Frame blendingが変えるのは、ゲームの映像だけです。どちらも[[ROMs_screen|ROMの画面]]、SAVES、タッチ操作には影響しません。

## Depth lighting

![Depth lightingを入れたところ](shots/depth-net-30.png)

**Depth lighting**は、ゲームが動いているあいだ、ネットでも、町でも、バトルでも、チャージマンの列車でも、世界に光をあてます。だれもが自分の形のやわらかい影を持ち、足場には明るい側と暗い側ができます。炎やクリスタルやチャージ中のバスターはまわりの床を照らし、奥の空は少しだけピントが外れます。ゲームのピクセルは、位置も、くっきりさも元のままです。HUD、会話の枠、エグゼ6のメニューには光があたりません。自分で入れるまでは切ってあり（`depth_lighting = on`）、[[PS_Vita]]と[[PSP]]にはありません。

### 3D depth

New 3DSでは、同じ行が**3D depth**になります。3Dボリュームで映像に奥行きがつき、世界は画面の奥へ下がり、ロックマンとウイルスも一緒に下がります。HUDと会話の枠は画面の位置です。最初から入っています（`depth_3d`）。切ると、3Dボリュームを動かしても何も起きません。

## 行の横のバトル

ページの行の下では、カーソルの下の行の説明の横で、エグゼ6のバトルが流れます。Displayの設定がすべてそのままかかっているので、行を変えると効果がその場で見えます。行ごとに場面があります。色、LCD 3x、Scaleには、ロックマンとMettaur（メットール）、Piranha、Puffyの撃ち合い。Frame blendingには、Mettaurの衝撃波を受けて点滅するロックマン（止まった絵では見せられないものです）。Smooth motionには、流れる空の下で自分の列を横に動くロックマン。

これはエグゼ6そのものです。プレイヤーのROMから、ゲームが持つ2台目のGBAの上で、音なしで、このページが出ているあいだだけ動きます。New 3DSはメモリにGBAが1台しか入らないので、代わりに止まっているゲームの画面がそこに映ります。

## 歴史

- {{v|0.4.0}}：Smooth motion。
- {{v|0.14.1}}：FillとStretch。
- {{v|0.19.0}}：Colour correction、Frame blending、LCD 3x。
- {{v|0.21.1}}：Depth lighting。
- {{v|0.22.0}}：New 3DSの3D depth。
- {{v|0.30.0}}：Depth lightingの見た目を一新。くっきりしたままのピクセル、1人に1つの影、光るもののまわりの明かり、チャージマンの列車にも光。

## ギャラリー

![Colour correctionなし](shots/gba-off.png)
![GBA](shots/gba-gba.png)
![VBA](shots/gba-vba.png)
![DS](shots/gba-nds.png)
![PSP](shots/gba-psp.png)
![LCD 3x](shots/gba-lcd3x.png)
![点滅するロックマンで見るFrame blending](clips/gba-blend.gif)
![Depth lightingなし](shots/depth-net-off-30.png)
![New 3DSで](shots/3ds.png)
