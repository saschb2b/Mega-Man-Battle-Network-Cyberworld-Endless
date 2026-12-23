---
type: Feature
title: "8. Time of day by act"
description: "Time of day by act (issue #90, `home_hour`): morning to night before the Nest, tinted onto Central Town's map and sprites as `scene_emu.c` draws it, since BN6 has no time of day."
tags: [world, home]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:34:23Z }
---

# 8. Time of day by act

Morning at the start, afternoon after act 1, evening after act 2, night
before the Nest: the run's progress on the town's sky. BN6 has no time of
day, so this is the engine's, and it leans on BN6's own effects first:
its towns' palette dim (Green and Sky Town's), its rain, snow and wind,
then a tint of the town's palettes where BN6 has none. Judged by captures
at every hour before it ships; [Fidelity](../../game/fidelity.md) names it.

As built (issue #90; the owner looked at the captures of every hour and approved them as they are, 6 October 2026):
BN6's own dim is a palette animation of Green and Sky Town's (their map
scripts load it while event `0xA9C` is set), which Central Town has none
of, so the hour is the engine's. Its picture is tinted as it is drawn
(`scene_emu.c`; draws change nothing in the game): each colour channel of
the map's layers and of the sprites over it times the hour's, a touch
warm in the afternoon, orange in the evening, a dim blue at night. mGBA's
picture names each pixel's layer (its top byte), so the chat's text
(BG0) keeps its colours, and with a chat box open so do the sprites in
its rows (its frame and the speaker's face). The PSP's core names no
layer, so there the box took the hour's colours too, dark blue at night,
until 23 December 2026. It's found by its outline now (`chat_box.c`), on
either core. Only the town's own map,
through its doors' fades too (the game is off the map while one fades,
and a door first flashed daylight), not under the PET's menu: Lan's
house, AsterLand, the Academy and Lan's HP keep BN6's light. The
hour is the run's (`home_hour`): morning at its start, then afternoon,
evening and night before the Nest (the endless net two acts an hour, a
new morning with each cycle). [December](../../game/seasons/december.md) brings BN6's snow and
gusts. The snow on the ground and the falling flakes take the hour
together, including on the [3DS](../../engine/stereo.md#falling-snow).

A profile's first morning is told by [the base camp](../../game/base-camp.md),
and it starts before the sun is up. Lan's room is dark at six and the light
comes in as Dad says he needs him. That first light (`TOWN_DAWN`) stays in
his room, his house and the town until he first comes home. The lab's own
light and the night in its window follow `home_hour`, except in the
opening and at the short net's end, which are always at night.
