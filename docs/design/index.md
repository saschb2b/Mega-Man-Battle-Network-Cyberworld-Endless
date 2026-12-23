# PET Design System

Start with the player’s task below or compare a [reusable atom or component](parts/) across screens. Each part describes its anatomy, when to use it, what to avoid and how to check it in play. Use `python3 build.py ui-atlas --list` to find a story or C helper. Run `python3 build.py ui-atlas`, then open `.build/ui-atlas/index.html`. Use `--ref origin/dev` to compare frames, or `--check` for a check without game data.

## Foundations

* [The PET in motion](language.md) - Give every mark a job in the network, from an almost silent save to the reveal of a guardian.
* [Colour by role](palette.md) - Choose ink by what it means against its field. The atlas reads the palette directly from the PET header.
* [Type and spacing](type-and-space.md) - Measure the actual letters and leave space for the longest value, binding and description.

## Components

* [Frames and title bands](frames.md) - Name one screen once and keep the diagonal title stripes clear.
* [Lists and focus](lists.md) - Use one clear focus mark and make page and scroll boundaries visible.
* [Navigator and information](navigator.md) - Keep a speaker, the selected subject and its explanation in the same reading area.
* [Mapped actions](shortcuts.md) - Put the player’s current binding where the action happens and keep it legible across devices.
* [Cards and previews](cards.md) - Show the item under the cursor in the visual language of the thing the player receives.

## Patterns

* [Confirm in place](confirmation.md) - Ask the question where the player was already reading, with the original choice still visible.
* [Notices and rewards](feedback.md) - Reserve attention in proportion to the event and keep the next action clear.
* [Challenges and access](access.md) - Separate a decision from a lock and show the requirement before a reward.

## Motion

* [Portraits and speakers](portraits.md) - Distinguish a resting Navigator from a speaking character and a living preview.
* [Signals and uncertainty](signals.md) - Show the presence and character of a threat without giving away an unseen guardian.
* [Timing and interruption](timing.md) - Let motion show a change of state while keeping input and the next decision predictable.

## Screens

* [Route selection](routes.md) - Compare the ways on the pad and let the player trace the selected way to its destination.
* [Dive Gift and reward picks](rewards.md) - Compare a memory module, chip pack and program in the same choice layout.
* [Navi Log and Request BBS](progress.md) - Give the selected goal a stable place for its context, progress and next action.
* [Setup and settings](settings.md) - Use a stable tab row, a list and one area for the setting’s effect.
* [PET collections](library-pages.md) - Browse chips, forms, colours and music with a distinct preview and a single active selection.
* [Archive, Lab and Den](activities.md) - Help the player try a choice within the world where it matters.
* [Field overlays](field.md) - Keep the playfield readable through arrival, navigation, a save and the approach to a fight.
* [Network and trade](connection.md) - Let the player distinguish access, an exchange and a temporary interruption.
* [Result and records](outcome.md) - Explain how the run ended before showing what the player earned.
* [The keynote's stage](stage.md) - Introduce a feature in a scene of the game’s own, with its name and its place on the screen behind the speaker.
* [Second display](second-screen.md) - Use the companion display to explain the current selection on the primary screen.
* [Original references](original.md) - Compare our pages with the original screens that established the PET language.
