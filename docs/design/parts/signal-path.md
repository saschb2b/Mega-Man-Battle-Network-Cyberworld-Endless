---
type: Component
title: "Signal path"
description: "The highlighted trace connects the selected route to its destination."
tags: [design, pet, ui]
group: Components
symbols: ["fork_link", "fork_panel_wave"]
roles: ["LOOK_GOLD", "LOOK_NAVY"]
contains: []
variants:
  route: [5, 94, 61, 61, ["Unknown · signal at the endpoint", "未知・終点に信号"]]
  revisit: [5, 94, 61, 61, ["Revisit · return ring", "再訪・帰還の輪"]]
  fork: [5, 94, 61, 61, ["Risk · selected branch", "危険・選択中の枝"]]
  missed: [5, 94, 61, 61, ["Signal lost · broken link", "信号消失・途切れた経路"]]
ja: ["信号の経路", "光る線で選択中のルートと行き先を結びます。", "枠と線と選択を合わせ、脅威に応じて信号のリズムを変え、価格は固定します。", "未知の相手を明かしたり、移動費を脅威と同じように点滅させたりしません。", "ナビの隣の幅60ピクセルに置きます。起点、光る枝、終点の板、枠は同じ選択を示し、光が道をたどります。", "最暗部で止め、信号消失と未知の行き先を比べます。動く光がなくても枠から選択行をたどれるか見ます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:50:00Z }
sources:
  - resource: docs/design/signals.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-missed.png
---

# Signal path

The highlighted trace connects the selected route to its destination.

## Specs

The route diagram uses a 60-pixel slot beside the Navigator. The origin, lit branch, endpoint plate and bracket share a selection. The pulse follows the path.

## Do

Align the bracket, trace and selection. Change the signal’s rhythm with the threat and keep the price still.

## Don’t

Don’t reveal an unknown guardian or give a travel cost the pulse of a threat.

## Accessibility

Stop on the dimmest phase. Compare a lost signal with an unknown destination. Follow the bracket to the selected row even without the moving light.

## Related

See [Signals and uncertainty](../signals.md) for behaviour and review checks. Compare [Count](count.md).
