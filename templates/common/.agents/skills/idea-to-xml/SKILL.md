---
name: idea-to-xml
description: Design and build an LVGL Pro XML UI from a text description or an idea. Asks one or two questions about the direction, builds the tokens, components, and screens, then proposes follow-up tasks such as animations, translations, and tests. Use when the user describes a UI or product in words and wants it created.
---

# Idea to XML

Read `AGENTS.md` at the project root first, if it is not in your context. Follow its
"Ground rules".

Build a working base UI quickly, then let the user choose what to add. Decide the details
yourself, and write the decisions down so the user can change them later.

## Steps

Show this checklist to the user and keep it up to date.

1. Ask about the direction, if needed
2. Write the goal and the decisions in `README.md`
3. Set up `project.xml` and `globals.xml`
4. Build the components, then the screens
5. Report and propose follow-ups

### 1. Ask about the direction, if needed

Read `README.md`, `project.xml`, `globals.xml`, `fonts/`, and `images/` first. Do not ask
what is already there or what the request already says.

Ask at most two questions, in one message, and only what you cannot decide well yourself.
Number the questions and the options, so the user can answer with "1a, 2c".

**1. The direction.** What the product is and who uses it, if the request leaves it open.
Propose an answer.

**2. The look.**

- a. You decide.
- b. There is a design guide or assets, for example a brand book, fonts, or images. Ask
  where they are. Take the colors, fonts, sizes, and spacing from them. Do not invent a
  value that they define.
- c. Collect reference images. Search the "Inspiration" sources below for the product
  type. Show three to five different directions, each with a link and one line about its
  style. The user picks one, or mixes them.
- d. There are references: images, web pages, or products. Ask where they are, and take
  the style from them. To rebuild an image of a UI exactly, use the `image-to-xml` skill.
  For a Figma export, use `figma-to-xml`.

Reference images give the look only. Do not put them in `images/`: their license
usually does not allow it.

Decide everything else: the screens, the flow, the subjects, the colors, the fonts. Take
the display size from `project.xml`.

### Where to get fonts, images, and ideas

Use what the project and the user already have first: `fonts/`, `images/`, a brand guide.
Then use the sources below. Check the license of each asset, put the license file next
to it, and list it in `ASSET_LICENSES.md` (see step 3).

| Need | Sources |
| --- | --- |
| Fonts | [Google Fonts](https://fonts.google.com): Inter, Roboto, Montserrat. For Chinese, Japanese, or Korean: Noto Sans. `templates/basic` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro) ships Montserrat |
| Icon fonts | [Font Awesome](https://fontawesome.com) (free set), as in `templates/basic` |
| Icons (SVG) | [Lucide](https://lucide.dev), [Feather](https://feathericons.com), [Heroicons](https://heroicons.com), [Material Symbols](https://fonts.google.com/icons). Convert with `<convert ... color_format="argb8888"/>`. Many use `currentColor`, which renders as nothing: replace it with a real color before the conversion, see [Images](https://lvgl.io/docs/pro/syntax/images) |
| Photos | [Unsplash](https://unsplash.com), [Pexels](https://www.pexels.com). Scale them down with `<convert ... width="..." color_format="rgb565"/>` to the size they are shown at |
| Simple shapes | Write the SVG yourself when the shape is easy to compute: tick marks, a ring, a star, a wave, a pattern. Save it in `images/` and convert it to PNG with `<convert>`. It needs no license |
| LVGL UIs | `examples/`, `tutorials/`, and `templates/basic/` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro). The `widgets` and `music` demos in [lvgl/lvgl](https://github.com/lvgl/lvgl/tree/master/demos) |
| Inspiration | [Dribbble](https://dribbble.com), [Behance](https://www.behance.net), [Figma Community](https://www.figma.com/community), [Mobbin](https://mobbin.com). Search for the product type, for example "thermostat UI" or "smartwatch dashboard" |

### 2. Write the goal and the decisions in `README.md`

Add a `## Goal` and a `## Spec` section near the top of `README.md`. Keep the rest of the
file. Do not wait for approval: this is the record of what you decided.

- **Goal:** two or three sentences: the product, the user, the main task.
- **Spec:**
  - The screens: name, purpose, main content.
  - The flow: from screen, to screen, the trigger.
  - The components, and where each one is used.
  - The subjects: name, type, range, who writes it (UI or application).
  - The look: the design guide or reference, and the style picked.
  - The assumptions you made.

Tokens (colors, spacing, fonts) are not in the spec: they go in `globals.xml`. The
display size goes in `project.xml`.

### 3. Set up `project.xml` and `globals.xml`

- `project.xml`: the display size.
- `globals.xml`: the tokens as `<consts>`, the `<fonts>`, the `<subjects>` from the
  spec, the `<images>`, and the shared `<styles>`, in this order: `validate` rejects
  `<styles>` before `<fonts>` or `<images>`.
- `ASSET_LICENSES.md` at the project root: list every image and font that the project uses,
  also the ones that were already there. For each one, give the file name, the source,
  and the license. If you cannot confirm the source or the license, write
  `unconfirmed`. Keep the license files next to the assets too.

### 4. Build the components, then the screens

Build from small to large. Use the tokens and subjects: a raw color or size in a view is
correct only for a value that is used once. Check each screen as `AGENTS.md` describes:
`validate`, `generate`, `compile`, `screenshot`, then look at the image and go through
the checklist in "With the CLI".

Use subjects and XML events for the flow. Use `<event_cb>` only when C must run.

### 5. Report and propose follow-ups

Report:

- The screens, components, and subjects created, with a screenshot of each screen.
- The assumptions from the spec.
- The `<event_cb>` callbacks the application must implement in C.
- The assets in `ASSET_LICENSES.md` whose license you could not confirm.
- What is not verified.

Then propose the follow-up tasks that fit this UI, numbered, and let the user pick. For
example:

- **Animations** (see "Animations" and "Styles" in `AGENTS.md`):
  - when a screen loads or changes,
  - looped animations that make a screen look alive,
  - small transitions when the user presses or changes something.
- **Translations:** `translations.xml` and a language switch. Ask which languages.
- **Tests:** one test per flow in the spec.
- **Another display size:** the `add-target` skill.
- **A dark or a second theme**, switched with a subject.
- **A README for the firmware developer:** the `write-readme` skill.
- **A review of the XML:** the `improve-xml` skill.

A screenshot shows one moment of an animation. After adding one, say what plays, and ask
the user to check it in the Editor.

#### Tests

If the user picks tests, write one test in `tests/` for each flow in the spec: set the
subjects, do the input, compare the subjects, and take a `screenshot_compare`. The steps
are in the "Tests" part of `AGENTS.md`. The input steps are pointer only (`click_on`,
`click_at`, `move_to`, `press`, `release`), and `subject_set` and `subject_compare` work
on `int` and `string` subjects only. If a flow needs something else, for example an
encoder or a float subject, do not write a test that only looks like it covers the
flow: list the flow as not verified. Run `lvglpro generate .`, then
`lvglpro run-all-tests .`. The first run creates the reference screenshots. Look at them
before you accept them.
