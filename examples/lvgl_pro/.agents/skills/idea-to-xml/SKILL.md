---
name: idea-to-xml
description: Design and build an LVGL Pro XML UI from a text description or an idea. Asks the needed questions, writes the goal and spec into README.md for approval, then builds tokens, components, screens, and tests. Use when the user describes a UI or product in words and wants it created.
---

# Idea to XML

Read `AGENTS.md` at the project root first, if it is not in your context. Follow its
"Working with the user" rules.

The spec in `README.md` is the contract. Build nothing before the user approves it.

## Steps

Show this checklist to the user and keep it up to date.

1. Ask
2. Write the goal and spec in `README.md`
3. Get approval
4. Set up `project.xml` and `globals.xml`
5. Build the UI, in the order picked in step 1
6. Add tests
7. Report

### 1. Ask

Read `README.md`, `project.xml`, `globals.xml`, `fonts/`, and `images/` first. Do not ask
what is already there. Then ask what is missing, in one message. Number the questions
and the options, so the user can answer with "1b, 2c, 3a".

**The basics**

- What is the product, and who uses it?
- The display size and the input: touch, buttons, or an encoder.
- The screens, and how the user moves between them.

**1. Is there a design system?**

- a. No. You decide.
- b. Some fonts, images, or other assets. Ask where they are, and whether the user
  copies them into `fonts/` and `images/` or you do.
- c. A complete design guide, for example a brand book. Ask where it is. Take the
  colors, fonts, sizes, and spacing from it. Do not invent a value that it defines.

**2. Is there a reference for the look?**

- a. No. You decide.
- b. Ask me questions. Then ask: light, dark, or a switch between them? Simple and
  clean, or vivid? The main color? Round or sharp corners?
- c. Collect reference images for me. Search the "Inspiration" sources below for the
  product type. Show three to five different directions, each with a link and one line
  about its style. The user picks one, or mixes them.
- d. Yes: images, web pages, or products. Ask where they are, and take the style from
  them. To rebuild an image of a UI exactly, use the `image-to-xml` skill.

Reference images give the look only. Do not put them in `images/`: their license
usually does not allow it.

**3. What data comes from the application?**

- a. You decide. Make a subject for each value the application sets (a temperature, a
  battery level) and each value the user sets (a brightness, a mode).
- b. The user lists them: name, type, and range. More can be added later.

**4. What else does the UI need?** Pick any.

- a. Translations. Which languages?
- b. Animations when a screen loads or changes.
- c. Looped animations that make a screen look alive.
- d. Small transitions when the user presses or changes something.
- e. Several targets, for example a small and a large display. Which sizes?
- f. Something else?

**5. Build step by step, or in one go?**

- a. Step by step. The user sees each stage and can change the direction early.
- b. In one go. The user sees the result only at the end, and it takes longer.

If the user says "you decide", decide, and write the choice in the spec. Use the
sources below, and show the user what you picked.

### Where to get fonts, images, and ideas

Use what the project and the user already have first: `fonts/`, `images/`, a brand guide.
Then propose sources from this list. Ask before you download anything. Check the
license of each asset, put the license file next to it, and write the source in the
spec.

| Need | Sources |
| --- | --- |
| Fonts | [Google Fonts](https://fonts.google.com): Inter, Roboto, Montserrat. For Chinese, Japanese, or Korean: Noto Sans. `templates/basic` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro) ships Montserrat |
| Icon fonts | [Font Awesome](https://fontawesome.com) (free set), as in `templates/basic` |
| Icons (SVG) | [Lucide](https://lucide.dev), [Feather](https://feathericons.com), [Heroicons](https://heroicons.com), [Material Symbols](https://fonts.google.com/icons). Convert with `<convert ... color_format="argb8888"/>`. Many use `currentColor`, which renders as nothing: replace it with a real color before the conversion, see [Images](https://lvgl.io/docs/pro/syntax/images) |
| Photos | [Unsplash](https://unsplash.com), [Pexels](https://www.pexels.com). Scale them down with `<convert ... width="..." color_format="rgb565"/>` to the size they are shown at |
| Simple shapes | Write the SVG yourself when the shape is easy to compute: tick marks, a ring, a star, a wave, a pattern. Save it in `images/` and convert it to PNG with `<convert>`. It needs no license |
| LVGL UIs | `examples/`, `tutorials/`, and `templates/basic/` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro). The `widgets` and `music` demos in [lvgl/lvgl](https://github.com/lvgl/lvgl/tree/master/demos) |
| Inspiration | [Dribbble](https://dribbble.com), [Behance](https://www.behance.net), [Figma Community](https://www.figma.com/community), [Mobbin](https://mobbin.com). Search for the product type, for example "thermostat UI" or "smartwatch dashboard" |

### 2. Write the goal and spec in `README.md`

Add a `## Goal` and a `## Spec` section near the top of `README.md`. Keep the rest of the
file.

- **Goal:** two or three sentences: the product, the user, the main task.
- **Spec:**
  - The screens: name, purpose, main content.
  - The flow: from screen, to screen, the trigger.
  - The components, and where each one is used.
  - The subjects: name, type, range, who writes it (UI or application).
  - The look: the design system or reference, and the style picked.
  - The extras from question 4, and the build order from question 5.
  - Open questions.

Tokens (colors, spacing, fonts) are not in the spec: they go in `globals.xml`. The
display size goes in `project.xml`.

### 3. Get approval

Show the spec. Ask the user to approve or correct it. Repeat until it is approved.

### 4. Set up `project.xml` and `globals.xml`

- `project.xml`: the display size. For several targets, the `<targets>`, see "Targets"
  in `AGENTS.md`.
- `globals.xml`: the tokens as `<consts>`, the `<fonts>`, the `<subjects>` from the
  spec, the `<images>`, and the shared `<styles>`, in this order: `validate` rejects
  `<styles>` before `<fonts>` or `<images>`.
- `ASSET_LICENSES.md` at the project root: list every image and font that the project uses,
  also the ones that were already there. For each one, give the file name, the source,
  and the license. If you cannot confirm the source or the license, write
  `unconfirmed`. Keep the license files next to the assets too.

### 5. Build the UI, in the order picked in step 1

Step by step, build in these stages. Skip a stage that the user did not ask for.

1. The components and the first screen.
2. The animations and transitions: see "Animations" and "Styling" in `AGENTS.md`.
3. The other screens.
4. The translations in `translations.xml`: see "Translations" in `AGENTS.md`.
5. The views for the other targets: see "Targets" in `AGENTS.md`.

After each stage, show the screenshots and ask whether to go on or to change the
direction. A screenshot shows one moment of an animation: say what plays, and ask the
user to check it in the Editor.

In one go, build the same stages without a stop.

Build from small to large. For each file:

1. Write it. Use the tokens and subjects. A raw color or size in a view is correct only
   for a value that is used once.
2. `lvglpro validate . --errorlimit 25`
3. For a screen: `lvglpro generate .` and `lvglpro compile .`, then
   `lvglpro screenshot . screens/<screen>.xml --out /tmp/<screen>.png --delay 300`.
   Look at the image. Check the sizes, and the list after the screenshot command in
   "With the CLI" in `AGENTS.md`.

In both orders, show the user the first screen before you build the others. A wrong style is cheaper to
fix on one screen than on all of them.

Use subjects and XML events for the flow. Use `<event_cb>` only when C must run.

Prefer XML. If a part is much simpler in C, for example custom drawing, write a widget.
See "Writing a widget" in `AGENTS.md`.

### 6. Add tests

Write one test in `tests/` for each flow in the spec: set the subjects, do the input,
compare the subjects, and take a `screenshot_compare`. The steps are in the "Tests"
part of `AGENTS.md`. The input steps are pointer only (`click_on`, `click_at`,
`move_to`, `press`, `release`), and `subject_set` and `subject_compare` work on `int`
and `string` subjects only. If a flow needs something else, for example an encoder or a
float subject, do not write a test that only looks like it covers the flow: list the
flow as not verified. Then:

```bash
lvglpro generate .
lvglpro run-all-tests .
```

The first run creates the reference screenshots. Look at them before you accept them.

### 7. Report

- The screens, components, subjects, and tests created.
- The `<event_cb>` callbacks the application must implement in C.
- The assets in `ASSET_LICENSES.md` whose license you could not confirm.
- The open questions from the spec.
- What is not verified.
