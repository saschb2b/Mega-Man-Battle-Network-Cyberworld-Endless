---
title: Frequently asked questions
summary: Short answers to the questions players ask most about Cyberworld Endless, each with the article that holds the answer in full.
categories: Project
sources: docs/GUIDE.md, docs/game/meta/seeded-runs.md, docs/world/level-design/virus-battler.md, docs/game/meta/souls.md, docs/game/fidelity.md, docs/engine/emulation/overview.md, docs/engine/emulation/why-an-emulator.md, docs/multirom/overview.md, server/README.md
redirects: FAQ
hatnote: A fault in the game is not a question: see [[Reporting_bugs]]. A game that will not start is under [[Troubleshooting]].
---
**Frequently asked questions** are answered here in a paragraph each, in the order players tend to meet them: the ROMs, online play, what the game sends, where it runs, how a run goes, and how the project works. Each answer ends at the article that has the rest.

## Which ROM do I need?

*Mega Man Battle Network 6: Cybeast Gregar* (USA), unmodified, as the `.gba` file dumped from your own cartridge. Its SHA-1 is `89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6`. The file's name does not matter: the game checks what is in it. Cybeast Falzar, other regions and the Legacy Collection's version do not work yet. [[ROMs]] has the files the game takes and what it says when it refuses one.

## Can Battle Network 5 join in?

Yes, if you have it. Put *Mega Man Battle Network 5: Team Colonel* (USA), unmodified, in the same folder as the BN6 ROM, and six of BN5's net areas turn up in runs in their own tiles and music, with BN5's viruses, chips, DarkChips and Navis, all fought in BN6's engine. In a SOUL BN5 run a beaten Navi of BN5's gives his Soul. The title says **BN5 found** as the game starts. [[Battle_Network_5]] lists what the ROM brings and how the game finds it.

## Can Battle Network 4 join in?

Yes, the same way. *Mega Man Battle Network 4: Red Sun* (USA) beside the BN6 ROM adds five of BN4's net areas, nine of its Navis as guardians, nine virus families, its chips and Program Advances, and a tournament of three Navis in a row on BN4's own bracket. The title says **BN4 found**. [[Battle_Network_4]] has the lists.

## How do I play online?

Through the gate in Lan's HP, where every run begins and where MegaMan comes home after each act. Step on it and say yes: the run is saved right there, and MegaMan logs in to a plaza on a server where up to eight players a channel meet. They talk in emotes and phrases from fixed lists (there is no free text), trade spare chips, fight NetBattles and dive the week's DeepNet. R, or the pad you came by, takes you home to the gate with the run as you left it. Nothing there makes a run stronger: the one thing that comes home is a chip you traded. [[Net_Square]] goes through the plaza.

## What is the NetPass?

What your games open online, as four stamps. **Square** is everyone's, with BN6 alone: walking, phrases and emotes, cards, the board and reading the trade offers. **Arena**, **Trade** and **DeepNet** need every game this version supports online: BN6 Cybeast Gregar, BN5 Team Colonel and BN4 Red Sun, all USA. It is a key item in the PET, and it shows at the gate before you go. [[NetPass]] says what each stamp opens.

## How do NetBattles work?

**Battle** on another player's card asks him for a practice NetBattle where both passes hold the Arena stamp. You fight with your MegaMen as they are, nothing is won or lost, and anyone else with the stamp can watch from the stands. It runs with rollback: each game plays on at once, guessing the other player's buttons, and rewinds the frames it guessed wrong. Two players who team up can fight another team, one by one or side by side. The New 3DS has no NetBattles, and the PSP no online play. [[NetBattles]] has the rules and the team battles.

## What is the week's DeepNet?

A net for the week, the same for everyone on a server: every Monday at 00:00 UTC each server opens a new one. The portal in the welcome plaza takes a pass with the DeepNet stamp straight onto its first layer, from the same start for all: the short net, the Standard folder, threat 0, no helpers and nothing your runs unlocked. Divers who stand near each other fight as a crew of up to four. Your own run waits in its save, your best depth goes on the board, and a dive unlocks nothing. [[DeepNet]] has the rest.

## What does a server keep?

The official server asks for no account and no e-mail, and never sees your ROM or your saves. While you are there it sees the address your game connects from, the name you chose, where MegaMan stands and his card. It keeps the trades made and the week's DeepNet board, daily totals with no names, and no log of who came and went. With no free text there is nothing to report: block a name from its card. [[Servers]] has what is kept and for how long.

## Can I host my own Net Square?

Yes, and it needs no ROM. For a LAN party, download the server for your computer and start it: it names the address the others give the Mr.Prog at the gate. For a Square that stays up, and that the browser and the 3DS reach too, one Compose file starts the server, its daily backup and the web server that gets its HTTPS certificate. [[Hosting_a_server]] goes through both.

## Why isn't the game included?

Because the ROM is the game. BN6's battles, chips, viruses, PET, shops and music all run from it on an embedded mGBA core; Cyberworld Endless builds the net around them and keeps the run going. No download and no page holds Capcom's data, so without the ROM there is no game. It is an unofficial fan project, not affiliated with or endorsed by Capcom. [[Fidelity]] says whose each part is, and [[Credits]] who owns what.

## Does the browser upload my ROM?

No. The player checks each file, BN6's and BN5's and BN4's if you add them, and keeps them with your saves in the browser's own storage (IndexedDB) on your device. The next visit starts straight away, and **Forget all** in its menu removes them. [[Browser]] has the rest.

## Does the game send anything?

Only if you say yes. At its first start the game asks once whether it may send anonymous play statistics, the cursor on No, and it sends nothing before a yes. A yes sends how runs and battles went, with no names, no IDs of you or your device, no server addresses and no files. Options' **Statistics** line shows your answer and asks again. Apart from that, the game looks on GitHub for a newer version at each start, a request that says nothing about you, and Options switches that off too. [[Anonymous_statistics]] lists every field sent, and [[Updates]] the look for a new version.

## Where can I play?

On handhelds with PortMaster (AmberELEC, ArkOS, Knulli, muOS, ROCKNIX and more), a Steam Deck, a Linux PC, Windows 10 and 11, a Mac, Android, an iPhone or iPad, a New 3DS, a Switch, a PS Vita, a PSP, a PS4, a PS5 (the consoles with custom firmware), and in a browser, a phone's too. On a touch screen the game draws its own D-pad and buttons round the picture. [[Installation]] has the way onto each system.

## How do I add it to Steam on a Deck?

In Desktop Mode, install the Flatpak from the releases, then run the script it brings from Konsole. Steam closes for a moment and opens again with the game in its library under Non-Steam, with its own capsule, banner and logo; in Gaming Mode, Steam hands it the Deck's controls. The AppImage offers the same on its first start. [[Steam_Deck]] has the line to paste.

## What is a run?

A run begins in Lan's room: step up to his PC and press R, and Lan jacks MegaMan in to his HP, whose pad leads into a net that is new every run. Three layers make an act, a guardian Navi waits at the end of each, and his Guardian Data takes MegaMan home. The short net is three acts, then the Cybeast Nest on layer 10, whose fall wins the run. A win opens the endless net: nineteen layers down to the Nest where the Cybeast Gregar itself waits, then again, harder. [[Run]] goes through it.

## How do I go past layer 10?

Win the short net first. A new game is ten layers, and the fall of the Cybeast Nest's guardian on layer 10 wins it. That win opens the endless net on the next run's setup: nineteen layers down to the Nest where the Cybeast Gregar itself waits, then around again, each cycle harder. [[Endless_Net]] has both.

## How does MegaMan get stronger?

On the first layer a Mr.Prog offers a gift: two HPMemory, a ★3 chip or a NaviCust program. Every guardian leaves Guardian Data: five HPMemory, his Navi chip, a Cross or a Soul by the run's form, and a choice of NaviCust programs. The second and fourth guardians grow the NaviCust to 5x4, then 5x5. Chips come from Mystery Data, Net Dealers and traders, rarer the deeper you go. [[MegaMan]] and [[Rewards]] have the details.

## Is there a cap on max HP?

Yes, BN6's own: HPMemory counts up to 1000 max HP, and past it only the NaviCust's HP+ programs raise it. At the cap the Net Dealer no longer sells HPMemory, a guardian's Guardian Data leaves its five out, and a rich Mystery Data or a kept vow gives a chip or zenny in its place. Below the cap an HPMemory still buys back the 20 max HP a DarkChip's battle cost. See [[HP#The_cap]].

## What happens when MegaMan is deleted?

The run is over. The title shows how deep you got, how many viruses and Navis you deleted, and your best depth, which stays. The guardians remember how your battles with them went, run after run. If a run ends before its first guardian, the next run's gift comes with an extra HPMemory. See [[Deletion]].

## What carries over between runs?

MegaMan starts every run as strong as the first time: what runs leave behind is options. From the second run NEW GAME opens a setup: the short or the endless net, a starting folder, MegaMan's form, a Cross or a Soul to bring from the first battle, a threat rung and helpers. Every chip he has held joins the Library, the NaviCust programs he has run with come back at later runs' vendors, and enough battle data brings the Battle Lab to Lan's HP. [[Unlocks]] lists what opens and by what.

## How do I open more starting folders?

Each of the ten beside Standard opens by a deed in any run: deleting any guardian, using a Program Advance, reaching layer 10 and so on. The setup's shelf shows every folder, a locked one with a hint at its deed; a bystander in the net may tell the deed itself, and after three runs with nothing new heard, the PET's Endless Net BBS posts one. [[Starting_folders]] lists all eleven and what opens each.

## How do I get Souls, and do they carry over?

Souls need the Battle Network 5 ROM beside BN6's, and a run that plays a Soul form: SOUL BN5 on the setup's FORM row opens once a Navi of BN5's has fallen as a guardian ([[Forms]]). There each guardian gives MegaMan a Soul for every battle of that run, and UNITE on the Custom screen gives up a chip of the Soul's kind to fight in it. The Souls stay with the run, but a later Soul run can bring one of those won before from the first battle. See [[Souls]].

## How do I get more Virus Data for the Virus Battler?

From Rare viruses in a run's ordinary battles, not from the Battler. The first Battler a profile meets gives the BtlrCard with Mettaur and Gunner on it; from then on every Rare virus deleted in any run adds its family to the card for good, 27 families in all. Rares come from act 3 on, in about three battles in a hundred. The sparring HeelNavi in Lan's HP lets the card's viruses try any Battler's pairs with nothing at stake. See [[Virus_Battler]].

## Can friends race the same net?

Yes. Type the same seed on the setup's Seed row: with the same setup, ROMs and version, everyone walks the same net, its areas, guardians and layers. Such a run opens nothing and sets no record, since it could be learned by heart. Every run's seed stands on its summary, so a good one can be passed on. See [[Seeds]].

## When is the run saved?

Each time MegaMan arrives on a layer and as a guardian's Guardian Data appears, whenever you choose Save in the PET, and when you quit while he is free to move (not in a battle, a talk or a guardian's scene). CONTINUE on the title brings you back there. See [[Saves]].

## Do my saves survive an uninstall?

On Android, an iPhone or an iPad, uninstalling deletes the app's files, so the app keeps a copy, `cyberworld-endless.cwsave`, in your ROM folder or a folder you choose in SAVES. After a reinstall, choose that folder again: the game finds the copy and offers it back. To move to another system, SAVES on the title exports the same file, and IMPORT on the other device shows both and asks which to keep. [[Saves]] has the steps.

## Can I change the keys?

Yes. The keyboard starts with the layout of Capcom's PC version (WASD move, J is A, K is B), and controllers use their own buttons. **Controls** in Options has a tab for the controller and one for the keyboard, and a row for each GBA button with two slots: choose one and press the button or key you want there. On a touch screen the MENU button sizes and moves the drawn buttons. [[Controls]] has every key and the screen's rows.

## What is BN6's own, and what is new?

BN6's own, running from your ROM: battles and viruses, chips and Busting Levels, the PET, shops and traders, the guardians' boss battles, the sprites, faces, text engine and music. Built by the engine in the game's formats: every layer's layout, its floors, its walls and what stands where. Written for the run: the Endless Net's story, what people say, the run summary. [[Fidelity]] goes through the game element by element.

## How does it run BN6?

An embedded mGBA core runs the game's own code from your ROM. Cyberworld Endless is the director around it: it builds each layer in the game's map formats, points the map tables of the core's in-memory copy of the ROM at it, and watches the game to move the run along. Your file is never written. [[Engine]] says how, and why it is an emulator and not a native port.

## Something broke. Where do I say so?

In an issue on [GitHub](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose), whose form asks for the version, your system, where in the run it happened and your save. On a handheld or a console, attach `log.txt` from the game's folder. Never attach a ROM. [[Reporting_bugs]] says what helps most.

## How do I hear about new versions?

Every version, what it brought and its trailer, is on the [versions page](site:versions/), the newest first, and its feed goes into any RSS reader. On GitHub, **Watch › Custom › Releases** tells you when a new version is out. New versions are announced on the project's Discord and its itch.io page too, and the game itself says so on its title when one is out. [[Community]] has the links.
