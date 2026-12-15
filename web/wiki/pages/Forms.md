---
title: Forms
summary: A run of Cyberworld Endless plays one of MegaMan's forms, chosen on the setup's FORM row, CROSS (BN6's Crosses and Beast Out), SOUL BN5 or SOUL BN4, and FORMS is the PET screen that lists the powers the run holds and picks the five Crosses for CROSSSELECT.
categories: MegaMan, Forms
sources: docs/releases/v0.25.0.md, docs/game/meta/forms-screen.md, docs/game/meta/forms.md, docs/game/meta/souls.md, docs/game/pet-menu.md, docs/game/looks.md, docs/GUIDE.md, src/core/run.h, src/scenes/title_setup.c
redirects: Forms_screen, FORM
image: shots/forms-screen.png
caption: FORMS: CROSSSELECT's five and the spares
infobox:
  Opens from: Forms, in the PET's menu
  Pages: CROSS and SOUL
  Crosses listed in battle: 5 of up to 10
  A swap costs: Nothing
  One a run (the FORM row): CROSS, SOUL BN5 or SOUL BN4
---
**Forms** are the bodies [[MegaMan]] can take in battle: BN6's [[Crosses]] and [[Beast_Out|Beast Out]], BN5's [[Souls]] and BN4's. A run plays one of the three systems, chosen on the setup's FORM row ([[#The_FORM_row|below]]), and **FORMS**, a screen of the [[PET]], shows the powers it holds. BN6 has no screen for this, so it is the game's own, drawn from BN6's pieces.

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

A run's form decides what a battle can call on, one at a time:

- in CROSS, another Cross chosen replaces the one he wears, and Beast Out in a Cross is that Cross's Beast, as in BN6;
- in a Soul form, UNITE takes the Beast Out emblem's place under OK while the last chip picked lights a held Soul, and there is no Beast Out;
- a run saved before the FORM row finishes as the mix it was: a Cross and a Soul are not worn together, and there is no Beast Out while a Soul is united.

Every form keeps its own colours; the look set under [[Colours]] is back with MegaMan's plain body. The [[Net_Square]] shows forms on nobody.

## The FORM row

A run plays one form, chosen on the FORM row of the setup's RUN page, with no mix.

| Form | What the run holds |
| --- | --- |
| CROSS | BN6's ten Crosses and Beast Out |
| SOUL BN5 | BN5's twelve Souls and Chaos Unison |
| SOUL BN4 | BN4's twelve Souls |

A new profile plays CROSS. SOUL BN5 opens once a Navi of BN5's has fallen as a guardian and SOUL BN4 once one of BN4's has, each with its game's ROM beside BN6's; SOUL BN4 needs BN5's ROM too. Every guardian pays in the run's form: his own power where his game is the form's, else the power of his kind (ToadMan gives SpoutCross in CROSS, HeatMan NapalmSoul in SOUL BN5), else one the run lacks. One power won before can be brought from the first battle, a Cross whose Navi has fallen as a guardian or a Soul an earlier run won, and guardians still pay beside it. In a Soul form the Cybeast's fall gives SoulT+1 in Beast Out's place, and the Standard folder is that game's own starting folder. The row names the best [[Threat|threat]] rung won with each form, and the week's [[DeepNet]] names a form of its own.

A run saved before the FORM row finishes as the mix it was, Crosses, Beast Out and BN5's Souls at once; the next run picks a form.

## History

- {{v|0.24.0}}: the forms screen; Forms in the PET's menu.
- {{v|0.25.0}}: the FORM row: a run plays CROSS, SOUL BN5 or SOUL BN4.
