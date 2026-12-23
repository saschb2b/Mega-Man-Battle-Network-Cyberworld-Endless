---
title: Reporting bugs
summary: Where a fault in Cyberworld Endless is reported (an issue on GitHub), what its form asks, and why the exported save and the log are what help most.
categories: Project
sources: docs/GUIDE.md, .github/ISSUE_TEMPLATE/bug.yml, .github/ISSUE_TEMPLATE/config.yml, docs/project/discord.md, docs/engine/saves.md
redirects: Bug_reports
hatnote: For a game that will not start or refuses a ROM, see [[Troubleshooting]] first.
---
**Reporting bugs** is done in an issue on the project's [GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose): the game froze, crashed or did something wrong. GitHub is where faults are tracked until they are fixed, so a report there is not lost, and each release's notes name what was mended. Reports in Japanese are welcome.

## Where a fault goes

| What you have | Where it goes |
| --- | --- |
| A fault: a freeze, a crash, a wrong picture, a chip or a Navi that does not act as in its own game | The [bug report's form](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose) on GitHub |
| An idea or a request | [Discussions' Ideas](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/categories/ideas), or the ideas forum on [Discord](https://discord.gg/mfZyWFvyfG) |
| A question about setup, ROMs or controls | The [[Frequently_asked_questions]], then [Discussions' Q&A](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/categories/q-a) or Discord's help forum |
| A mistake in this wiki | **Report a mistake** in the sidebar |

A fault told on Discord is not lost either: reports there are gathered into issues, and the report is answered with its issue's link. Straight to GitHub is still the shorter way.

## What the form asks

The form's fields are what it takes to play your run again.

| Field | What to write |
| --- | --- |
| Version | The title screen shows it in the bottom left corner |
| System and device | Which of the [[Installation|systems]], and on a PortMaster handheld the device and its firmware; a phone's model; which browser |
| Your ROMs | The edition of each, as the [[ROMs_screen|ROMs screen]] names it: USA or Japan, and for [[Battle_Network_4]] Red Sun or Blue Moon |
| Where were you? | A battle, a guardian's battle, a dark layer, a tournament, walking a layer, the town or Lan's HP, the Net Square, a menu, the title |
| Layer and area | The layer's number and the area's name, as far as you know them |
| What happened | What you did right before it, and what the game did then: froze with the music still playing, went black, closed, showed the wrong thing |
| In a battle | The chip you used last, the form you were in, and the enemies on the field |
| After CONTINUE | Whether it happens every time, sometimes, or only that once |

## Your save

The save is the one thing that lets the developer load your exact run. On the title press L (Q on a keyboard) for [[Saves|SAVES]] and export it: the game says where it put `cyberworld-endless.cwsave`. In the browser it is **Save backup** in the player's menu. On Android, an iPhone or an iPad the same file already lies in the folder the game keeps its copy in. If GitHub refuses the file, zip it first.

The file holds your run and your profile and no ROM, so it is safe to share. Never attach a ROM, to an issue or anywhere else.

## The log

On a PortMaster handheld, `ports/cyberworld/log.txt` holds the last start's output. On a New 3DS, a Switch, a PS Vita, a PSP, a PS4 and a PS5, `log.txt` lies in the game's folder beside the saves. It is written anew at every start, so copy it before starting the game again. A photo of the screen or a short video helps as much as a screenshot.

## See also

- [[Troubleshooting]]: the messages a start can show and what they mean.
- [[Community]]: where players talk.
