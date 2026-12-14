---
name: idea-to-xml
description: Design and build an LVGL Pro XML UI from a text description or an idea. Asks one or two questions about the direction, builds the tokens, components, and screens, then proposes follow-up tasks such as animations, translations, and tests. Use when the user describes a UI or product in words and wants it created.
---

# Idea to XML

Read `AGENTS.md` at the project root first, if it is not in your context. Follow its
"Ground rules". Build a working base UI quickly, then let the user choose what to add.

## 1. Ask about the direction, if needed

Read `README.md`, `project.xml`, `globals.xml`, `fonts/`, and `images/` first. Ask at most
two questions, in one message, and only what the request leaves open. Number the
questions and the options, so the user can answer with "1a, 2c".

**1. The direction.** What the product is and who uses it. Propose an answer.

**2. The look.**

- a. You decide.
- b. There is a design guide or assets. Ask where they are, and take the colors, fonts,
  sizes, and spacing from them. Do not invent a value that they define.
- c. Collect reference images: show three to five directions from the "Inspiration"
  sources, each with a link and one line about its style. The user picks or mixes them.
- d. There are references. Take the style from them. To rebuild an image of a UI
  exactly, use `image-to-xml`. For a Figma export, use `figma-to-xml`.

Reference images give the look only. Do not put them in `images/`: their license
usually does not allow it. Decide everything else yourself. The display size is in
`project.xml`.

## 2. Assets

Use what the project and the user already have first. Put the license file next to each
asset, and list every font and image of the project in `ASSET_LICENSES.md` at the root:
the file name, the source, and the license, or `unconfirmed`.

| Need | Sources |
| --- | --- |
| Fonts | [Google Fonts](https://fonts.google.com): Inter, Roboto, Montserrat. For Chinese, Japanese, or Korean: Noto Sans. `templates/basic` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro) ships Montserrat |
| Icon fonts | [Font Awesome](https://fontawesome.com) (free set), as in `templates/basic` |
| Icons (SVG) | [Lucide](https://lucide.dev), [Feather](https://feathericons.com), [Heroicons](https://heroicons.com), [Material Symbols](https://fonts.google.com/icons). Convert with `<convert ... color_format="argb8888"/>`. Many use `currentColor`, which renders as nothing: replace it with a real color before the conversion |
| Photos | [Unsplash](https://unsplash.com), [Pexels](https://www.pexels.com). Scale them down with `<convert ... width="..." color_format="rgb565"/>` to the size they are shown at |
| Simple shapes | Write the SVG yourself when the shape is easy to compute: tick marks, a ring, a star, a wave, a pattern. It needs no license |
| LVGL UIs | `examples/`, `tutorials/`, and `templates/basic/` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro). The `widgets` and `music` demos in [lvgl/lvgl](https://github.com/lvgl/lvgl/tree/master/demos) |
| Inspiration | [Dribbble](https://dribbble.com), [Behance](https://www.behance.net), [Figma Community](https://www.figma.com/community), [Mobbin](https://mobbin.com). Search for the product type, for example "thermostat UI" |

## 3. Write the decisions in `README.md`

Add `## Goal` and `## Spec` near the top, and keep the rest of the file. Do not wait for
approval: this is the record of what you decided, and `write-readme` builds on it.

- **Goal:** two or three sentences: the product, the user, the main task.
- **Spec:** the screens (name, purpose, content), the flow (from, to, trigger), the
  components and where they are used, the subjects (name, type, range, written by the UI
  or the application), the look, and the assumptions you made.

Tokens go in `globals.xml`, not in the spec.

## 4. Build

Set up `project.xml` and `globals.xml`, then build the components, then the screens.
Check each screen as `AGENTS.md` describes.

## 5. Report and propose follow-ups

Report the screens with a screenshot of each, the assumptions, the `<event_cb>` callbacks
the application must write in C, the assets with an `unconfirmed` license, and what is not
verified.

Then propose the follow-ups that fit this UI, numbered, and let the user pick:

- **Animations:** when a screen loads or changes, looped ones that make a screen look
  alive, or small transitions on press and change. A screenshot shows one moment: say
  what plays, and ask the user to check it in the Editor.
- **Translations:** `translations.xml` and a language switch. Ask which languages.
- **Tests:** one per flow in the spec, see "Tests" in `AGENTS.md`. A flow that needs an
  encoder or a float subject cannot be tested: list it as not verified.
- **Another display size:** the `add-target` skill.
- **A dark or a second theme**, switched with a subject.
- **A README for the firmware developer:** the `write-readme` skill.
- **A review of the XML:** the `improve-xml` skill.
