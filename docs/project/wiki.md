---
type: Process
title: "The wiki"
description: "The site's wiki (web/wiki/, built by tools/site_wiki.py): MediaWiki's structure as the roguelike wikis on wiki.gg apply it and where it was taken from, the sources' format (frontmatter, wiki links, navboxes, categories, the sidebar, planned pages), the manual of style every article is written to, how to add an article, and the switch-over from the FAQ: the forwarding pages that keep its old addresses and their map."
tags: [project, site, wiki]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T16:45:00Z }
sources:
  - { id: mos-layout, title: "Wikipedia's Manual of Style, Layout: an article's order", resource: "https://en.wikipedia.org/wiki/Wikipedia:Manual_of_Style/Layout" }
  - { id: infobox, title: "Wikipedia's Help:Infobox", resource: "https://en.wikipedia.org/wiki/Help:Infobox" }
  - { id: navbox, title: "Wikipedia's Navigation template: navboxes", resource: "https://en.wikipedia.org/wiki/Wikipedia:Navigation_template" }
  - { id: sts, title: "The Slay the Spire wiki on wiki.gg: its main page and articles", resource: "https://slaythespire.wiki.gg/" }
  - { id: isaac, title: "The Binding of Isaac: Rebirth wiki on wiki.gg", resource: "https://bindingofisaacrebirth.wiki.gg/" }
  - { id: deadcells, title: "The Dead Cells wiki on wiki.gg", resource: "https://deadcells.wiki.gg/" }
  - { id: hades, title: "The Hades wiki on wiki.gg", resource: "https://hades.wiki.gg/" }
---

# The wiki

The site carries a wiki of the game at `wiki/` (Japanese: `ja/wiki/`),
which took the FAQ's place (The switch-over, below). Each article is one markdown
file; `tools/site_wiki.py` renders them at build time, as
`tools/site_versions.py` renders the release notes (both through
`tools/site_markdown.py`), and `build.py site` calls it. The site itself is
described in [The site and its media](../code/site-and-media.md); this page
holds the wiki's structure, its sources' format and the manual of style the
articles are written to.

## The structure, and where it was taken from

The owner's condition was that the structure is not invented: it is
MediaWiki's, read from Wikipedia's rules
([Manual of Style/Layout](https://en.wikipedia.org/wiki/Wikipedia:Manual_of_Style/Layout),
[Help:Infobox](https://en.wikipedia.org/wiki/Help:Infobox),
[Navigation template](https://en.wikipedia.org/wiki/Wikipedia:Navigation_template))
and from how four roguelike wikis on wiki.gg apply them (the main pages and
articles of [Slay the Spire](https://slaythespire.wiki.gg/),
[The Binding of Isaac: Rebirth](https://bindingofisaacrebirth.wiki.gg/),
[Dead Cells](https://deadcells.wiki.gg/) and [Hades](https://hades.wiki.gg/),
surveyed 29 November 2026).

| Part | What it is here |
| --- | --- |
| Addresses | `wiki/` is the Main Page; an article is `wiki/Page_Name/`, underscores for spaces, sentence case but for proper names (`Version_history`, `Net_Square`). An entity's page is its singular name (`NaviCust`), a class or list page is plural (`Areas`, `Guardians`). Names that collide take parentheses (`Arena_(online)`). The Japanese page has the same name under `ja/wiki/` and its title in Japanese. |
| Main Page | The blocks the four wikis share: a welcome line with the article count, About the game, entry tiles by category, the newest version (linking `versions/`), Community, Contribute. It is an article like any other, `Main_Page.md`. |
| Article | Wikipedia's order: hatnote, infobox (top right; under the lead on a phone), lead (it opens with the page's name in bold: "**X** is a ..."), table of contents (made by the build from four headings up), sections, Notes, History, Gallery, See also, navboxes, categories last. No breadcrumbs: none of the wikis has them. |
| Class and list pages | An intro with counts, then a table per sub-class. |
| Navbox | A box at the foot named for the class, its members grouped by the class's natural axis. An article carries every navbox that lists it, by construction. |
| Categories | `wiki/Category/Name/`, made by the build from the articles' `categories`, listing its members. |
| Sidebar | Navigation (Main page, All pages, Random page, Version history), the content groups, Tools (Edit this page and Page history on GitHub, Report a mistake), the other language. The search's box is in the head, over an index the build writes (`wiki/search.json`), looked up in the browser. |
| Red links | A link to an article that does not exist is drawn red, as MediaWiki draws it. The test fails on one unless `web/wiki/planned.txt` names its target. |
| Redirects | An article's frontmatter names its old titles; the build writes a stub at each that forwards. |

### What was bent

MediaWiki writes a namespace with a colon (`Category:Events`,
`Special:AllPages`). A file's name cannot hold one on Windows, and GitHub's
artifacts refuse it (CI uploads `build/site` with `actions/upload-artifact`),
so the namespaces are folders in the addresses: `wiki/Category/Events/` and
`wiki/Special/AllPages/`. The titles and the links keep MediaWiki's form
(`Category:Events`, `[[:Category:Events]]`); `Category` and `Special` are
no article's name. Random page is a link the page's script answers from the
search's index, not a page of its own.

## The sources

| File | What it holds |
| --- | --- |
| `web/wiki/pages/Page_Name.md` | An article. `web/ja/wiki/pages/Page_Name.md` is its Japanese one, under the same name. |
| `web/wiki/navboxes/NAME.txt` | A navbox, both languages' words in the one file. |
| `web/wiki/categories/Name.md` | A category's own title and intro (optional; `web/ja/wiki/categories/` its Japanese one). Without it the category is named by its address. |
| `web/wiki/sidebar.txt` | The sidebar's content groups, in a navbox's format. |
| `web/wiki/planned.txt` | Articles in flight: `Page_Name \| 日本語の題`, a line each; empty since the switch-over, and while it names a page the wiki is out of the sitemap. A line may stay once its page is written; the written page wins. |
| `web/wiki/template.html`, `web/ja/wiki/template.html` | The frame, and in a script block of JSON (`wiki-words`) the words the build needs. `{wiki:name}` marks what the build fills. |
| `web/wiki/wiki.css`, `wiki.js` | The look (the PET's pieces of `web/assets/site.css`) and the search. |

The build takes the sources and templates out of `build/site`. Nothing
there is in git: the written pages, the categories, All pages, the redirect
stubs and the search's index exist only in the built site.

### An article's frontmatter

```
---
title: Net Square
summary: One sentence, for the page's description and the search.
categories: Online, Places
sources: docs/online/overview.md, docs/GUIDE.md
redirects: Square, Net_Square_(online)
hatnote: For the gate that leads there, see [[Lan's_HP]].
image: shots/online-square.png
caption: The welcome plaza
infobox:
  Kind: Place
  Players: 8 a channel
  Opens:
  Since: {{v|0.13.0}}
toc: no
---
```

`title` and `summary` are required, and `sources` on every article but the
Main Page: the docs and files the article rests on, by their paths in the
repository, so that a change to a concept finds its article (`build.py
lint` holds every `docs/` path named to one that exists). `categories`,
`sources` and `redirects` are lists with commas between. `infobox` takes
the indented `Label: value` lines under it as its rows, in order; a row
with no value is a sub-heading. `image` is the infobox's picture and
`caption` its words. `toc: no` leaves the contents box out. The Japanese
article has the same `categories`, `sources`, `redirects` and `image`, and
as many infobox rows; its `title`, `summary`, `hatnote`, `caption` and the
rows' words are Japanese.

### An article's text

Markdown as the release notes write it (headings from `##`, paragraphs,
lists, tables, quotes, fenced code), and:

| Mark | Makes |
| --- | --- |
| `[[Page_Name]]` | A link under the page's title in the reader's language |
| `[[Page_Name\|words]]` | A link under other words |
| `[[Page_Name#Section]]`, `[[#Section]]` | A link to a section, by its English anchor (the heading's words, underscores for spaces), on Japanese pages too. Under no words of its own it reads as the section's heading in the reader's language, after the page's title where the page is another ("Saves § When a run is saved") |
| `[[:Category:Name\|words]]` | A link to a category's page |
| `{{v\|0.13.0}}` | That version, linking its place on `versions/` (History sections) |
| `{{version}}`, `{{version_date}}`, `{{articles}}` | The newest version from the CHANGELOG, its date, the number of articles |
| `[words](site:download/)` | A link to another page of the site, in the reader's language |
| `![caption](shots/name.png)` alone in a paragraph | A picture at the right with its caption; several lines of them, a gallery. `shots/` is `docs/screenshots/`, `clips/` is `docs/clips/`; a clip's `.gif` plays as its video |

A Japanese page's headings take the English page's anchors by position, so
both pages' sections are linked by the same names; the two must have the
same headings, level by level.

### A navbox, and the sidebar

```
title: Online
title.ja: オンライン
page: Net_Square

Places | 場所
  Net_Square, Trade_Central, Arena_(online)
Play | 遊び
  NetBattles, DeepNet, Emotes
```

`page` is the class's own page, which the title links and which carries
the box too. A group is a line with its name and, after a bar, its Japanese
one; its members are the indented lines under it, commas between. A member
is a page's name, shown under that page's title, or `Words=https://...`
for a link out (the sidebar's Discord and GitHub).

## Manual of style

The sections' sessions and every later edit write to this.

- **The reader is a Battle Network player.** Never explain BN6's own
  mechanics (the Custom screen, codes, the PET), only what this game adds
  or changes. For the original games' data (a chip's damage, a virus's HP)
  link The Rockman EXE Zone's wiki rather than copying tables
  ([Sources](../research/sources.md)).
- **No Capcom assets or text dumps.** No table that lists Capcom's chip or
  enemy descriptions; names in prose and in tables are fine, as the guide
  uses them. Pictures are whole frames from `docs/screenshots/`
  and clips from `docs/clips/` (the site's `shots/`, `clips/`), never a
  sprite, mugshot or logo cropped out.
  A picture an article lacks is made as the release pictures are: a
  named entry in `build.py`'s `SCREENSHOTS` (the wiki's own are its
  `WIKI_SHOTS`), `python3 build.py screenshots NAME`, then its line in
  the article and in the Japanese one.
- **Every fact has a source.** It comes from the [player's guide](../GUIDE.md),
  the knowledge base or the code, and the article's `sources:` names the
  docs it rests on. Where the docs are silent, read the code; never guess.
  Claims about the original games follow [Sources](../research/sources.md):
  looked up, and written as verified or assumed.
- **Plain, precise prose** (the no-slop skill): no marketing voice, no
  bold-heading lists where a paragraph reads better. Player-facing names:
  PortMaster (every firmware, never one alone), Saschb2b with a capital S.
  Never name or link another fan engine used only as research.
- **Japanese pages are written for Japan's players**, as `web/ja/` is: the
  game is ロックマンエグゼ6, BN's names as Capcom's Japanese releases write
  them, the ROMs they need said plainly (the Japanese cartridges work as the
  North American ones do; what BN6 says itself is Japanese then, and the
  game's own lines stay English). They are articles of their own, not
  word-for-word translations, with the same sections.
- **Sections from the wikis' common stock** where they fit: Effects,
  Obtaining, Behavior, Strategy, Notes, History, Gallery, See also. History
  lists the versions that changed the thing, each `{{v|X.Y.Z}}`. Begin
  the bullet with the version. The build supplies its date from the
  CHANGELOG and a jump to History beside the title. For a change on dev
  use the version in the current draft release title. Until dated, the
  entry reads “In development” and links to the unreleased changes.
- **The lead** opens with the page's name in bold and says what the thing
  is in one sentence; a reader who stops there has the answer. A class or
  list page's intro gives its counts, then a table per sub-class.
- **Links**: a page's first mention of another article links it; a section
  does not link the same page twice. Headings hold no links.

## A guardian's page

Every Navi of the [Guardians](../../web/wiki/pages/Guardians.md) article's
tables and both super bosses have a page of their own, as the roguelike
wikis give each boss one. A page says what this game does with the Navi and
links The Rockman EXE Zone for his own data; it copies none of it.

- **Names**: as the game shows them (`SpoutMan`, `EraseMan`, `LarkMan`); BN6's
  Navi takes the plain name and another game's of the same name the
  parentheses (`TomahawkMan_(BN5)`, `Colonel_(BN5)`), and where no BN6 Navi
  has the name both take them (`SearchMan_(BN5)`, `SearchMan_(BN4)`), each
  with a hatnote to the other.
- **Infobox**: kind, game, the ROM needed, his card, his element and
  weakness (BN6's), the areas, the acts, HP by act under a sub-heading, his
  Cross or Soul, his Navi chip, since which version.
- **Sections**: Where he guards (a table of act, band, version and HP),
  Behavior (only what a run adds: his shape on the net, his words, the
  net's rumor, the dealer's word), Strategy (MegaMan's battle data,
  retold from `src/layer/guardian_lines.c`; a line where there is none
  yet), Rewards (his Guardian Data, and what his record opens), Notes,
  History, Gallery.
- **The numbers**: BN6's versions by act follow `src/core/pacing.c`'s bands
  over the ROM's HP; another game's are the pacing report's
  ([BN5's Navis](../game/bosses/bn5-navis.md), [BN4's Navis as guardians](../game/bosses/bn4-navis.md)).
  A change to a band or a pool changes these pages with the `Guardians`
  tables.
- **Categories**: `Guardians` and the game's (`BN6_guardians`,
  `BN5_guardians`, `BN4_guardians`, `Super_bosses`); the `Foes` navbox lists
  them by game.

## Adding an article

1. Write `web/wiki/pages/Page_Name.md` and `web/ja/wiki/pages/Page_Name.md`.
   No shared file changes: the article joins All pages, the search, its
   categories' pages and the sitemap by being there.
2. `web/wiki/planned.txt` is empty and stays so: a link to a page that is
   not written fails the check. Only where one branch is to link a page
   another branch writes does the page's line go in (at the file's end),
   and it comes out with the page: while the file names a page, the
   wiki's articles are out of the sitemap. (While the ten sections were
   written at once, the file named every page and no section touched it,
   so that no two branches changed it; a page both written and planned
   passes the check for that.)
3. A class's navbox is a new file in `web/wiki/navboxes/`; an article
   carries it by being listed there.
4. `python3 tools/site_wiki.py --check` names what is wrong with the
   sources, and `python3 tests/test_wiki.py` checks the written pages
   (`build.py test` runs it). To look at it: `python3 tools/site_wiki.py
   .build/wiki-site`, the folder served (`python3 -m http.server`) with
   `docs/screenshots` and `docs/clips` linked there as `shots` and `clips`,
   or `build.py serve` for the whole site.

## What is checked

`tools/site_wiki.py`'s `check()` reads the sources: every English article
has its Japanese one with the same headings level by level, the same
pictures, infobox rows, categories, redirects, sources and sequence of
version links in the body. The checks also require a title, a
summary and sources on each; the lead's bold name; every picture one of
`docs/screenshots` or `docs/clips`; no link, navbox member or sidebar
member to a page that is neither written nor planned (a page both
written and planned passes); every
`[[Page#Section]]` a section there is; every `{{v|...}}` a released
version (or the draft at the start of a History item) and no markdown
left as text in a written page. `tests/test_wiki.py`
adds the written pages' side, as `tests/test_site.py` has it for the other
pages (language, canonical address, hreflang, the bar's link to the other
language, every link's file and anchor, the Japanese page's ids and
pictures as the English one's, the search's index complete), and runs the
same over a small wiki of its own, `tests/wiki/`, into which each fault is
put and looked for.

## The switch-over

The wiki was written beside the FAQ (`web/faq/`, the PET's E-Mail with 25
letters) and took its place on 29 November 2026, once its ten sections
were in. Since then:

- **Every page's bar says Wiki** where FAQ stood (`wiki/`, the Umami event
  `go-wiki` with where it was pressed), the footers and the not-found
  page's plates too; the wiki's own template marks it current. The pages'
  links into the FAQ (`faq/#online`) lead to the article and section that
  answers.
- **`planned.txt` is empty**, so the articles are in the site's sitemap
  (`site_wiki.sitemap`: none while it names a page, so that no search
  engine is sent to a wiki of red links), and a link to a page that is not
  written fails the check. A line goes in again only for a page another
  branch is to link before it is written, and comes out with that page.
- **The FAQPage data** (schema.org, for search engines) is on the wiki's
  [Frequently asked questions](../../web/wiki/pages/Frequently_asked_questions.md)
  in both languages: `build.py`'s `faq_structured` reads the written page,
  each section's heading a question, its first paragraph the answer. A
  question added there is in the data by being there; its answer stays
  one paragraph that ends at the article that has the rest.

### The FAQ's old addresses

Links to the FAQ stand in past release notes, the CHANGELOG, the itch.io
page and wherever players posted them, so `web/faq/index.html` and
`web/ja/faq/index.html` stay as forwarding pages. Each holds one link for
each of the 25 letters, under the letter's old id (`<a id="rom"
href="../wiki/ROMs/">`), and one for the bare address (`id="all"`,
the wiki's Frequently asked questions). Its script reads the address's
anchor and goes to that link; without scripts a `meta refresh` leads to
Frequently asked questions, whose answers each end at their article, and
the links stand in the page. Both pages are `noindex`, their canonical
address the wiki's article, and both hold the same map: the addresses are
relative, so `ja/faq/#rom` leads to the Japanese article.

`tests/test_site.py` holds them: the 25 ids as the FAQ had them, each
target an article (not an old title) and a section that article has, the
two languages the same. So a heading renamed in an article a letter leads
to fails the test until the map follows, and so does an article moved to
a new name. The map itself:

| The FAQ's anchor | Leads to |
| --- | --- |
| `#rom` (Which ROM do I need?) | `wiki/ROMs/` |
| `#bn5` (Can Battle Network 5 join in?) | `wiki/Battle_Network_5/` |
| `#bn4` (Can Battle Network 4 join in?) | `wiki/Battle_Network_4/` |
| `#online` (How do I play online?) | `wiki/Net_Square/` |
| `#netbattle` (How do NetBattles work?) | `wiki/NetBattles/` |
| `#deepnet` (What is the week's DeepNet?) | `wiki/DeepNet/` |
| `#server` (What does a server keep?) | `wiki/Servers/#What_a_server_keeps` |
| `#host` (Can I host my own Net Square?) | `wiki/Hosting_a_server/` |
| `#why-rom` (Why isn't the game included?) | `wiki/ROMs/#Why_no_game_is_included` |
| `#upload` (Does the browser upload my ROM?) | `wiki/ROMs/#What_happens_to_the_file` |
| `#statistics` (Does the game send anything?) | `wiki/Anonymous_statistics/` |
| `#where` (Where can I play?) | `wiki/Installation/` |
| `#deck` (How do I add it to Steam on a Deck?) | `wiki/Steam_Deck/#Adding_it_to_Steam` |
| `#run` (What is a run?) | `wiki/Run/` |
| `#stronger` (How does MegaMan get stronger?) | `wiki/MegaMan/#What_a_run_gives_him` |
| `#deleted` (What happens when MegaMan is deleted?) | `wiki/Deletion/` |
| `#carries` (What carries over between runs?) | `wiki/Unlocks/` |
| `#saves` (When is the run saved?) | `wiki/Saves/#When_a_run_is_saved` |
| `#keep-saves` (Do my saves survive an uninstall?) | `wiki/Saves/#What_survives_an_uninstall` |
| `#keys` (Can I change the keys?) | `wiki/Controls/#The_controls_screen` |
| `#original` (What is BN6's own, and what is new?) | `wiki/Fidelity/` |
| `#how` (How does it run BN6?) | `wiki/Engine/` |
| `#bug` (Something broke. Where do I say so?) | `wiki/Reporting_bugs/` |
| `#news` (How do I hear about new versions?) | `wiki/Community/#Hearing_of_new_versions` |

An article that is renamed keeps its old title in its `redirects`, as any
other; the forwarding pages name the new one.
