---
title: 初期フォルダ
summary: ランを始められる11種類のフォルダ。それぞれの戦い方、ロック中に出るヒント、開く条件、どこから来たフォルダか。
categories: Between_runs
sources: docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/meta/shelf.md, docs/game/meta/decisions.md, docs/game/meta/design.md, docs/game/meta/folders-measured.md, docs/game/meta/forms.md, docs/game/meta/rumors.md, src/core/meta.h, src/core/meta_text.c, CHANGELOG.md
redirects: Shelf, Starting_folder
hatnote: ラン中のフォルダについては[[Folder|フォルダ]]へ。
image: shots/shelf-states.png
caption: Folderの行の3つの状態：開いている、ヒントつきでロック中、開き方を聞いたあと
infobox:
  種類: [[Unlocks|開くもの]]
  フォルダ数: 11
  最初から開いている: Standard
  選ぶ場所: JACK-IN SETUPのRUNページ
  登場: {{v|0.2.0}}、棚は{{v|0.24.0}}
---
**初期フォルダ**は、[[Run|ラン]]を始めるときの30枚のフォルダです。全部で11種類。Standardは最初から開いていて、残りの10種類は、どのランでもよいので決まった出来事を起こすと開き、そのあとはずっと使えます。[[Unlocks|開くもの]]のひとつで、同じネットを別の戦い方で進むためのもの。強くなるためのものではありません。

ゲーム内の文章は英語なので、フォルダの名前とヒントは英語のまま書きます。

## 棚

![0.24.0で加わった4つのフォルダ](shots/shelf-folders.png)

JACK-IN SETUPのFolderの行は11種類すべてを順に見せ、開いている数を名前の横に出します（"Folder 3/11"）。フォルダの状態は3つです。

| 状態 | 行の表示 | インフォメーションの欄 |
| --- | --- | --- |
| 開いている | 名前。そのランで使える | どんな戦い方のフォルダか |
| ロック中 | LOCKEDの札のうしろに、うすい字で名前 | 戦い方と、その下に開き方のヒント。何をすればよいかまでは書かれない |
| 聞いた | ロック中と同じ | 戦い方と、開く条件そのもの（"Delete any guardian to open it"） |

ロック中のフォルダは、見るだけで選べません。30枚の中身はかくれたままで、Aを押すとエグゼ6のエラー音。ランは、行が最後に見せていた開いているフォルダで始まります。開いたばかりのフォルダにはNEWが付きます。

## フォルダの一覧

| フォルダ | 戦い方 | ロック中のヒント | 開く条件 | 由来 |
| --- | --- | --- | --- | --- |
| Standard | エグゼ6の最初のフォルダそのまま | | （最初から） | エグゼ6のNEW GAME |
| Blade | Sコードのソード系でLifeSwordをねらう。うしろの列にはとどかない | Opens when something big falls（大物がたおれるとき） | ガーディアンをだれか1体デリートする | このゲームのもの、{{v|0.2.0}} |
| Storm | エレキ系のチップ。水属性には2倍、ほかにはふつう | Opens where lightning strikes hardest（雷がいちばん効くところ） | 水属性のガーディアン（アクアマンかダイブマン）をデリートする | このゲームのもの、{{v|0.2.0}} |
| Z-Canon | コードがならぶ3つの[[Program_Advances|プログラムアドバンス]]（GigaCan1、WideBrn1、FlmHook1）と、LifeSwordのソード3枚。ほとんどが近距離 | Opens when chips work as one, in order（チップが順番にひとつになるとき） | プログラムアドバンスを使う | このゲームのもの、{{v|0.17.0}} |
| Busting | LとRコードの強力なチップ。リカバリー系は1枚もない | Opens for an act with no safety net（命づななしの幕に） | リカバリー系のチップを使わずに1幕をクリアする | このゲームのもの、{{v|0.17.0}} |
| Lean | Bか＊コードの7種類。どの5枚でも一度に選べるが、ほかの芸はない | Opens deep down in the Net（ネットの深いところで） | レイヤー10に着く | このゲームのもの、{{v|0.17.0}} |
| Steady | エグゼ6のExtraFolderにRecov30が4枚。Standardより一段上で、コードが少ない | Opens for a Navi who lasts（長く持ちこたえるナビに） | 第3幕に着く | エグゼ6のフォルダ、{{v|0.24.0}} |
| Navi | ブラストマン、ダイブマン、サーカスマンのチップと、同じコードの小さなチップ、敵を止める手だて。残りは軽い | Opens when a friend helps（仲間が手を貸すとき） | ナビチップを使う | エグゼ6のNaviフォルダを初期用に、{{v|0.24.0}} |
| Ember | GrasSeedで草を生やし、その上に炎のチップで2倍。とどく距離は短い | Opens in the heat of a big fight（大勝負の熱のなかで） | ヒートクロスの姿でガーディアンをデリートする | このゲームのもの、{{v|0.24.0}} |
| Tide | AとTコードの水属性。炎属性には2倍。泡と氷で敵を止める | Opens where the flames burn hottest（炎がいちばん熱いところ） | 炎属性のガーディアン（ヒートマンかブラストマン）をデリートする | このゲームのもの、{{v|0.24.0}} |
| Breaker | AとBコードのAreaGrab、CrakShot、Geddon。敵のパネルを奪うか壊す。ダメージは小さく、穴は自分の側にも開く | Opens when their ground gives way（相手の足場がくずれるとき） | 敵の立てるパネルが3枚以下の状態でバトルに勝つ（穴は数えない） | このゲームのもの、{{v|0.25.0}} |

どれも、助っ人の有無にかかわらず、どのランでも開き、開いたままです。フォルダができる前にすませていた出来事も数えられます。ヒートマンかブラストマンをすでに倒していたプロフィールでは、Tideは最初から開いていました。

ソウルの[[Forms|フォーム]]のラン（[[Forms#The_FORM_row|FORMの行]]）では、Standardはそのゲームの最初のフォルダになります。SOUL BN5ならエグゼ5の、SOUL BN4ならエグゼ4のNEW GAMEのフォルダです（エグゼ6にないコードは近いものに置きかえ：AirShotは＊、Vulcan1はS）。

## 開き方を聞く

ヒントの先の答えは、ネットの中にあります。

- **うわさ。** [[Layers|レイヤー]]の通りすがりのナビが、ロック中のフォルダの開き方を、友だちの話として教えてくれることがあります（"My buddy deleted a guardian! Next dive, his whole folder was swords!"）。まだ聞いていないロック中のフォルダについてだけ、そして準備の画面が棚を一度見せたあとにだけ話します。聞いたあとは、準備の画面もランのまとめも、条件をそのまま書きます。ほかのひみつは[[Rumors|うわさ]]へ。
- **BBS。** 何も新しく聞けないままランが3回終わると、[[PET]]のメールのエンドレスネットBBSに、棚の順で次のフォルダの開き方が書きこまれます。数えなおしはそこから。行きづまっても、3ランごとにひとつは聞けます。

ランのまとめの「いちばん近い目標」も同じ決まりです。ロック中でまだ聞いていなければ "The Blade folder opens when something big falls."、聞いたあとは "Delete any guardian to open the Blade folder."。

## ランで変わること

ネットで手に入るチップは、初期フォルダにいちばん多いコードに寄ります。チップそのものは抽選どおりで、そのチップにそのコードがあれば、そのコードで出ます。ネットディーラー、最初のプレゼント、チップトレーダーはいつも寄り、ミステリーデータとバトルの報酬は半分の確率で寄ります。助っ人のAll \*を入れるとすべてのチップが＊コードになり、コードの意味がなくなるので、LeanとZ-Canonの持ち味はほとんど残りません（[[Unlocks#Helpers|助っ人]]）。

## メモ

- プロフィールの最初のランには準備の画面がなく、Standardで始まります。
- 今週の[[DeepNet|ディープネット]]へのダイブは、何が開いていてもStandardです。
- 古い6種類は、手札の引きやラン全体を測ったうえで見直され、0.24.0の4種類はエグゼ6のフォルダと、このゲームで考えた型から選ばれました。

## 歴史

- {{v|0.2.0}}：Standardに加えて、BladeとStorm。
- {{v|0.17.0}}：Z-Canon、Busting、Lean。
- {{v|0.24.0}}：棚（すべてのフォルダを表示、ロック中はヒント、開き方はネットで聞く）。Steady、Navi、Ember、Tide。Z-Canonは3つのプログラムアドバンスを軸に組みなおし。
- {{v|0.25.0}}：Breaker。パネルで戦うフォルダ。

## ギャラリー

![Z-Canon：順番に選んだCannon3枚がGigaCan1に](clips/folder-zcanon.gif)
![Ember：GrasSeedの草の上にFireBrn1で2倍](clips/folder-ember.gif)
