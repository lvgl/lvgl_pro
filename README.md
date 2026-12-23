<p align="center">
  <a href="https://lvgl.io/pro" title="LVGL Pro homepage">Website</a> |
  <a href="https://lvgl.io/docs/pro" title="LVGL Pro documentation">Docs</a> |
  <a href="https://lvgl.io/docs/pro/ai" title="Information for AI agents">For AI</a> |
  <a href="https://viewer.lvgl.io" title="Try LVGL Pro in your browser">Try Online</a> |
  <a href="https://github.com/lvgl/lvgl_pro/releases" title="Download LVGL Pro">Download</a> |
  <a href="https://forum.lvgl.io/c/lvgl-pro/17" title="Get help and share your work">Forum</a> |
  <a href="https://lvgl.io/pro/pricing" title="Licensing and pricing">Licensing</a>
</p>

<br>

<p align="center">
  <img src="https://lvgl.io/github-assets/logo-colored.png" height="50px" alt="LVGL">
</p>

# Complete UI Development Workflow for AI and Humans

Editor, CLI, Figma integration, and online viewer for LVML (LVGL XML), where
agents and humans develop, test, debug, and ship production-ready embedded UIs. LVGL Pro exports plain LVGL C code, or the XML can be loaded at runtime, so the UI can be updated without a firmware update. LVML is the recommended way to build LVGL UIs, and LVGL is the foundation underneath.

The Editor, CLI and the related tools are free for evaluation and non-commercial use.

<br/>

<div align="center">
  <img src="https://github.com/user-attachments/assets/8cef0f05-0ff1-4766-8dfd-1d15e47f181a" height="500" alt="Building an embedded UI in LVGL Pro with instant preview">
</div>

<br/>

## LVML: Declarative UI Development

LVML describes UIs in standard XML, in a declarative way. This has several advantages over writing LVGL C code by hand:

| | LVML | C |
| --- | --- | --- |
| **Code size** | Short and compact | Longer, with more boilerplate |
| **Readability** | Clear structure | Harder to follow with boilerplate and custom solutions |
| **Learning curve** | Similar to HTML | Needs C and the LVGL API |
| **Structure** | One standard way to structure UIs | Each project structures its UI differently |
| **Maintainability** | Plain XML, easy to review | Harder to review |
| **Tooling** | Easy for tools and scripts to read and change | Harder to change automatically without errors |
| **Common errors** | Declarative, so the error-prone parts are handled internally | Memory leaks and object lifetime issues are easy to introduce |
| **Development experience** | Live preview, Figma import, and a CLI for CI/CD | Build your own preview and test setup |
| **AI agents** | The CLI validates the XML, and with a sign-in also takes screenshots and runs tests | The agent has to build and run the firmware to check its work |

## Use the power of LVML with LVGL Pro

LVGL Open is the foundation of LVML, and LVML is the foundation of LVGL Pro. LVGL Pro is a toolkit that makes LVML easy to use for single developers, teams, and AI agents alike:

- See the UI as you type LVML, with no rebuilding or flashing.
- Write and run tests, try out data bindings, add translations, and manage assets.
- Develop UIs for multiple target resolutions in one project.
- Import Figma designs with one click.
- Let AI agents use the CLI to validate, take screenshots of, and iterate on the UI they wrote.
- Push your work to a GitHub repo and share a link to try it in a browser.

## LVML syntax example

If you are already familiar with the C API of LVGL, XML will be familiar too, because it exposes the same properties under the same names:

<img width="394" height="188" alt="A dashboard screen with a title, a slider bound to a subject, and a button" src="https://github.com/user-attachments/assets/c9a1e690-2844-465d-925d-3da26c3ceee2" />

```xml
<screen>
  <view>
    <column gap="{space_lg}" pad="{space_lg}">
      <lv_label text="Device Dashboard" style_text_font="font_h3" />

      <row vertical_align="center" gap="12" pad="4">
        <lv_slider width="240" bind_value="subject_brightness" />
        <lv_label text="{subject_brightness}" />
      </row>

      <lv_button>
        <lv_label text="Apply Setting" />
        <event_cb callback="my_callback" trigger="clicked" />
      </lv_button>
    </column>
  </view>
</screen>
```

Here `<row>` and `<column>` are custom components, `{space_lg}` is a constant, and `{subject_brightness}` keeps the label in sync with the slider.

See the [XML syntax documentation](https://lvgl.io/docs/pro/syntax) for the full reference,
and the [built-in widgets](https://lvgl.io/docs/pro/built_in_widgets) for the properties of every widget.

## Get Started

### Try it in your browser

Open the [LVGL Pro Online Viewer](https://viewer.lvgl.io) and select an example or tutorial. No installation is required.

### Install the Editor

1. Download LVGL Pro for Windows, Linux, or macOS from the [GitHub Releases](https://github.com/lvgl/lvgl_pro/releases) page or the [LVGL Pro website](https://lvgl.io/pro#download).
2. Launch the editor and select the **Free Community** license.
3. Click the Learn more button, open a screen, change a property, and see the preview update immediately.
4. Explore the generated C code and run the project on your target.

### Work with an AI agent

1. Run the CLI with `npx -y -p node@24 -p @lvgl/lvglpro lvglpro <command>`, or install it with `npm install --global @lvgl/lvglpro` (Node 24 or newer).
2. Without signing in, `new-project` creates a project and `validate` checks projects of up to 10 XML files. Neither needs an account or a EULA acceptance.
3. `generate`, `screenshot`, the UI tests, and larger projects need a sign-in with `lvglpro login`. Signing in includes accepting the EULA, so the user does it, not the agent. Signing in is free for evaluation and non-commercial use. Commercial projects need a license, which also provides a token.
4. If you are an AI agent and the user has not signed in, write and validate the LVML first, then ask the user to sign in so you can run `generate` and `screenshot`. Do not fall back to C.

This repository has what an agent needs to write valid LVML:

- [`lvgl_widgets_xml/`](https://github.com/lvgl/lvgl_pro/tree/master/lvgl_widgets_xml): the schema of every built-in widget for each LVGL version (for example `v9.6.0/`), with all properties, styles, and enums.
- [`examples/`](examples), [`tutorials/`](tutorials), and [`templates/`](templates): real, valid LVML projects.
- Every new project includes an [`AGENTS.md`](https://github.com/lvgl/lvgl_pro/blob/master/templates/common/AGENTS.md) with the XML syntax and the workflow, skills such as `idea-to-xml`, `figma-to-xml`, and `open-to-xml`, and the LVGL MCP server in `.mcp.json`.

Learn more about the [CLI](https://lvgl.io/docs/pro/cli) and the [AI workflow](https://lvgl.io/docs/pro/ai).

### Examples in the Docs

The examples in the documentation of [LVGL Open](https://lvgl.io/docs/open/widgets) and [LVGL Pro](https://lvgl.io/docs/pro/built_in_widgets) contain both the XML and the C code.

## Licensing

Start free, buy seats online, or license your product. There are no royalties and no per-unit fees.

* **Community:** Free, for makers, personal use, open-source projects, and evaluation. The CLI is included with a daily usage limit: sign in with `lvglpro login`. Validating a project of up to 10 XML files needs no sign-in.
* **Developer:** $3,990 per seat per year, for growing teams. Buy online and start right away. Unlimited products and product variants.
* **Product:** $20,000 per product, for OEMs shipping a few products. Up to 5 seats, valid for 5 years, with one product variant included.
* **Platform:** Custom. Mix seat, product, and floating licenses on multi-year terms.

Startups and crowdfunded projects can get the Developer license for $990 per seat per year, with up to 2 seats per company. Projects on a Renesas MCU can get a free license.

See the current plans at [lvgl.io/pro/pricing](https://lvgl.io/pro/pricing).

Whatever happens, you own the output. It is **plain LVGL C** that you can keep maintaining by hand even when the licence expires.

With LVGL Runtime, you can also load the XML files at runtime, without exporting C code and rebuilding the firmware. This works for components only: widgets are backed by C. Contact us at [lvgl@lvgl.io](mailto:lvgl@lvgl.io) to learn more.

## Feedback

LVGL Pro is developed together with the LVGL community and the teams using it in real products.

Please [open an issue](https://github.com/lvgl/lvgl_pro/issues) to report a bug, suggest an improvement, or request a feature.

You can also reach us through the [LVGL Forum](https://forum.lvgl.io) or at [lvgl@lvgl.io](mailto:lvgl@lvgl.io).

Thank you! ❤️

