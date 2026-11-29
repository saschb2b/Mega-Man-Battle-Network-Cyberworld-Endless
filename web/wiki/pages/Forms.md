---
title: Forms
summary: Forms are the bodies MegaMan takes in a battle of Cyberworld Endless, BN6's Crosses and Beast Out and BN5's Souls, and FORMS is the PET screen that lists the ones a run holds and picks the five Crosses for CROSSSELECT.
categories: MegaMan, Forms
sources: docs/game/meta/forms-screen.md, docs/game/meta/forms.md, docs/game/meta/souls.md, docs/game/pet-menu.md, docs/game/looks.md, docs/GUIDE.md, src/core/run.h, src/scenes/title_setup.c
redirects: Forms_screen, FORM
image: shots/forms-screen.png
caption: FORMS: CROSSSELECT's five and the spares
infobox:
  Opens from: Forms, in the PET's menu
  Pages: CROSS and SOUL
  Crosses listed in battle: 5 of up to 10
  A swap costs: Nothing
  One a run (the FORM row): Not in the released game yet
---
**Forms** are the bodies [[MegaMan]] can take in battle: BN6's [[Crosses]] and [[Beast_Out|Beast Out]], and with the BN5 ROM BN5's [[Souls]]. A run holds them side by side, and **FORMS**, a screen of the [[PET]], shows which it holds. BN6 has no screen for this, so it is the game's own, drawn from BN6's pieces.

## The forms screen

Forms is a row of the PET's start menu, after MegaMan. The band names the screen FORMS and counts CROSSSELECT's rows filled ("5/5"). Where the run holds both Crosses and Souls, the screen has two pages, CROSS and SOUL, and L and R turn between them.

### Crosses

![A swap: ElecCross taken up, the cursor on a spare](shots/forms-swap.png)

A run can hold ten Crosses and CROSSSELECT lists five. The page is the folder editor's two windows: the five on the left, the other Crosses held on the right as spares.

- A takes the Cross under the cursor up, and the cursor goes to the other window; A there swaps the two; B puts it back.
- A swap is one in for one out, so the five stay five. It costs nothing and can be made whenever the PET opens.
- With five or fewer held, all of them are CROSSSELECT's and A only buzzes.

A run that never opens the screen plays by BN6's rule, the first five held. Once five are chosen, a Cross won later waits among the spares. The run keeps the choice through a quit and CONTINUE; a new run starts with none.

### Souls

![The SOUL page](shots/forms-souls.png)

The other page lists each Soul the run holds by its name and the kind of chip it takes to unite. There is nothing to equip: every held Soul is ready in every battle.

### The information box

Under both pages BN6's INFORMATION box says what the cursor is on: a Cross's name, the attacks that hit it twice as hard and what it does more; the question while a Cross is taken up; a Soul's chip. On a [[Second_screen|second screen]] a panel follows the cursor with the same.

## One at a time

A battle can call on all of them, one at a time:

- a Cross and a Soul are not worn together, and another chosen replaces the one he wears;
- there is no Beast Out while a Soul is united;
- Beast Out in a Cross is that Cross's Beast, as in BN6;
- UNITE takes the Beast Out emblem's place under OK while the last chip picked lights a held Soul.

Every form keeps its own colours; the look set under [[Colours]] is back with MegaMan's plain body. The [[Net_Square]] shows forms on nobody.

## The FORM row

The game holds a second way to play, built and not yet switched on in a released version: one form a run, chosen on a FORM row of the setup, with no mix.

| Form | What the run holds |
| --- | --- |
| CROSS | BN6's ten Crosses and Beast Out |
| SOUL BN5 | BN5's twelve Souls and Chaos Unison |
| SOUL BN4 | BN4's twelve Souls |

As it is built: a new profile plays CROSS, and a Soul form opens once a Navi of its game has fallen as a guardian. Every guardian pays in the run's form: his own power where his game is the form's, else the power of his kind (HeatMan's Fire gives NapalmSoul in SOUL BN5), else one the run lacks. One power won before can be brought from the first battle, and guardians still pay beside it. In a Soul form the Cybeast's fall gives SoulT+1 in Beast Out's place, and the Standard folder is that game's own starting folder.

Until it is switched on, every run is the mix this page describes: Crosses, Beast Out and BN5's Souls at once.

## History

- {{v|0.24.0}}: the forms screen; Forms in the PET's menu.
