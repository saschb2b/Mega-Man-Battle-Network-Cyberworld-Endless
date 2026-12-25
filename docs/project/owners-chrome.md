---
type: Process
title: "Working through the owner's Chrome"
description: "How an agent works on the project's outside pages (Discord, itch.io, YouTube Studio, Buy Me a Coffee) through Claude in Chrome, the owner's signed-in browser: a window that stopped drawing, which pages save on a scripted click and which need a real one, native file pickers, and editing the owner's own Discord message."
tags: [project, discord, itch, youtube]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-08T15:30:00Z }
sources:
  - { id: notes, title: "Agents' notes from the itch.io page (2026-10-25 on), the Discord server's set-up (2026-11-19, 2026-11-29) and Buy Me a Coffee's page (2026-11-29)", resource: "Claude's memory folder on the owner's machine, outside the repository" }
---

# Working through the owner's Chrome

The project's outside pages are edited through Claude in Chrome, where the
owner is signed in: the [Discord](discord.md) server, the [itch.io](itch.md)
page, [YouTube](youtube.md) Studio and the Buy Me a Coffee page. The
built-in browser meets Cloudflare's checkbox on itch.io and holds none of
his sign-ins. Anything posted from his account is his to approve and
written in his voice (AGENTS.md, The owner's standing calls).

## A window that stopped drawing

When the owner's Chrome window is minimized or covered, `screenshot` times
out after 30 seconds on every page ("renderer may be frozen"), `find`
lists controls as hidden, and clicks by ref or coordinate arrive only now
and then (a `pointerdown` listener on `document` shows whether one
arrived). JavaScript, `get_page_text`, `read_page`, `type` and navigation
keep working, so the work goes on by script where a page allows it:

| Page | What saves without a real click |
| --- | --- |
| Buy Me a Coffee | A scripted `.click()` on its buttons. The About editor (Quill) takes a scripted `paste` with `text/html`; the membership form's editors `text/plain` only; plain inputs the native value setter plus `input` and `change` events. |
| itch.io's edit page | Redactor's `code.set` then `code.sync` (a second `code.sync` after a moment where the first left the textarea empty), then Save; the form's submit event is the proof, and a fetch of the edit page shows what was stored. |
| Discord | Channel settings, renames, topics, deletes and a drag reorder by scripted events; the server's own settings (roles, Onboarding) and a post's **Publish** need real clicks. **Publish** is the megaphone in the post's hover toolbar (`aria-label` "Veröffentlichen", "Veröffentlicht" once done): a scripted `mouseover` on the post draws the toolbar with `pointer-events: none`, so a click at its coordinates lands on the list; while the window draws, a click by the button's ref from `find` reaches it, then **Bestätigen** in the "Bist du sicher?" dialog (0.26.0). A post's toolbar under the channel's header takes no click either: scroll it lower first. |
| YouTube Studio | Nothing: it ignores scripted clicks (`isTrusted` false). A coordinate click at the Save button's `getBoundingClientRect()` centre saves while input is delivered; check the button's `disabled` after each try and the public watch page after. |

A window that does not draw gives a page no animation frames either, and
Studio's dialogs open on one: **Details wiederverwenden** took the click and
its picker stayed `display: none` (0.30.0). Frames by timer opened it:
`window.requestAnimationFrame = cb => setTimeout(() => cb(performance.now()), 16)`.
A second click meanwhile leaves the dimming backdrop above the dialog, where
it takes the clicks: `tp-yt-iron-overlay-backdrop{pointer-events:none!important}`.
Check that a field has the focus before typing, since Studio's player takes
stray letters as its shortcuts, and take a parts input at (0, 0) off the page
once its files are read: a click by the ref of a hidden control lands there.

If clicks stay dropped, ask the owner to bring Chrome to the front rather
than retrying.

## File pickers

An upload button opens a native file picker, which freezes the tab until
the owner cancels it. Never click one, nor a neutral spot by guess on a
page that has them (use a heading's rect). Instead patch
`HTMLInputElement.prototype.click` to capture `type=file` inputs, move the
captured input next to a visible control with an `aria-label` so it is in
the accessibility tree, and `file_upload` to it; or set its files from a
`DataTransfer` built from a File read off an injected input. Large text
(a devlog's 43 KB of HTML, itch's picture script) goes the same way, read
in the page with `files[i].text()`, rather than pasted through the
context.

## Editing the owner's own Discord message

The discord-sweep skill posts; an edit of his earlier message (as `#links`
was edited) goes: focus the message box (`[role="textbox"]`) and dispatch
a `keydown` of ArrowUp, which opens his last message for editing; select
the edit box's contents with a Range and dispatch a `paste` ClipboardEvent
with the new text as `text/plain` (line breaks kept); read the box back,
then a `keydown` of Enter saves it. Masked links work as
`[words](<url>)`, the angle brackets keeping Discord from drawing preview
cards.
