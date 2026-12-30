# AGENTS.md

How to work in this LVGL Pro project. The UI is written in LVML (LVGL XML): HTML-like markup that the Editor or the CLI turns into plain LVGL C code. You do not hand-write the C.

## Ground rules

1. **Never invent an attribute.** Each widget's exact API is in a schema file, and the schemas are not part of this project. Read the one you need before writing: `lv_slider` is at `https://raw.githubusercontent.com/lvgl/lvgl_pro/master/lvgl_widgets_xml/v<version>/lv_slider.xml`. Style properties and enums are in `globals.xml` in the same folder. [Built-in widgets](https://lvgl.io/docs/pro/built_in_widgets) has the same API as readable pages. Read `lvgl_version` in `project.xml` and use that schema folder: `lvgl_version="9.6.0"` is the folder `v9.6.0`. Reading a subject in `{ }` needs LVGL v9.6 and Editor v2.1+. Below that, an expression is computed only once, so use the [legacy elements](#legacy-elements) instead.
2. **Reuse before you create.** Read this project's `globals.xml` and `components/` first. The constant, the style and the button you were about to invent are often already there.
3. **Check your work with the CLI.** After a change, run `lvglpro validate .`, then `generate` and `compile`, then `screenshot` and look at the image: validation says the XML is legal, not that the UI looks right. Run the tests if the project has any. Validate when every file of the change is written: a new component and the screen that uses it are one change. See [With the CLI](#with-the-cli). If the CLI is not installed, install it, or run it with `npx -y -p node@24 -p @lvgl/lvglpro lvglpro <command>`. `validate` needs no login and no token for up to 10 XML files, so a missing login is no reason to skip it. Without a login, stop after `validate`, tell the user which checks you skipped, and ask them to sign in to unlock them. Do not switch the UI to C because of the missing login. If the CLI cannot run, say so.
4. **Ask the LVGL MCP server about LVGL itself.** `.mcp.json` (and `.vscode/mcp.json` for VS Code) in this folder connects it at `https://lvgl.mcp.kapa.ai/`. Prefer it over recalling LVGL APIs from memory.
5. **Prefer components.** Components are pure XML, so they can be loaded at runtime without a firmware update. Write a widget only when a part is much simpler in C, for example custom drawing. A widget needs a C implementation and a C parser, and every change needs a new build of the preview. See [Writing a widget](#writing-a-widget).

## Where to look things up

| Question | Where |
| --- | --- |
| What can this tag accept? | `lvgl_widgets_xml/v<version>/lv_*.xml` in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro/tree/master/lvgl_widgets_xml), or [Built-in widgets](https://lvgl.io/docs/pro/built_in_widgets) |
| What style properties and enums exist, including the event names? | `lvgl_widgets_xml/v<version>/globals.xml`, same repo |
| How does feature X work? | [XML syntax](https://lvgl.io/docs/pro/syntax/overview), one page per topic |
| All CLI commands and options | [CLI](https://lvgl.io/docs/pro/cli) |
| What does real, good XML look like? | This project's own files, then in [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro): `examples/lvgl_open/` (130+ small example screens), `tutorials/` (one screen per concept), `templates/basic/` (a small design system with reusable components) |
| Anything about LVGL itself | The MCP server in `.mcp.json` |
| How to convert an LVGL C application to XML? | [Migration from C code](https://lvgl.io/docs/pro/migration/from-c-code). The `lvgl_app2pro` tool reads the widgets of the running app. It is in `tools/lvgl_app2pro/` of [lvgl/lvgl_pro](https://github.com/lvgl/lvgl_pro) |
| How to work with a Figma export? | [Figma plugin](https://lvgl.io/docs/pro/figma). A new export overwrites every file marked `OWNED_BY=FIGMA`. Before you edit one, change the mark to `OWNED_BY=USER`: later exports then skip that file |

## Project layout

```
project.xml       ← the LVGL version, the targets and the display sizes
globals.xml       ← shared consts, styles, fonts, images, subjects
translations.xml  ← optional, the same string in several languages
fonts/            ← TTF files, and the generated bin or C files
images/           ← PNG images, the SVG or JPEG sources of `<convert>`, and the generated image files
components/       ← reusable elements in pure XML: <api>, <consts>, <subjects>, <styles>, <animations>, <view>, <previews>
widgets/          ← elements backed by handwritten C: <api>, <consts>, <styles>, <view>, <previews>
screens/          ← full screens: <consts>, <subjects>, <styles>, <animations>, <view> (no <api>, no <previews>)
tests/            ← optional, XML tests
sim/              ← the PC simulator, nothing in it ships in the firmware
```

All `src_path` values are relative to the project root. In `globals.xml`, put `<styles>` after `<fonts>` and `<images>`: `validate` rejects it before them. One file per component, widget or screen, and the filename is its tag: `my_button.xml` is used as `<my_button/>`.

## Example

```xml
<!-- components/row.xml: the file name is the tag, so it is used as <row/> -->
<component>
  <!-- What an instance can set -->
  <api>
    <!-- A plain prop is read once, at creation -->
    <prop name="title" type="string" default="Untitled"/>
    <!-- bindable: follows a subject the caller passes in { }. No default, so it is mandatory -->
    <prop name="value" type="int" bindable="true"/>
    <!-- An inner element that the caller can add children to -->
    <slot name="trailing"/>
    <!-- A named visual state, per instance. A local subject under the hood -->
    <variants>
      <variant name="size" options="small large" default="small"/>
    </variants>
  </api>

  <!-- Local constants. Shared ones go in globals.xml -->
  <consts>
    <int name="gap" value="8"/>
    <int name="limit" value="20"/>
  </consts>

  <!-- Initialized once, so { } here takes only constants and literals -->
  <styles>
    <style name="style_row" bg_opa="0" pad_all="{gap}"/>
    <style name="style_row_pressed" bg_opa="50%"/>
    <style name="style_danger" bg_color="0xd33"/>
    <style name="style_large" pad_all="{gap * 2}"/>
  </styles>

  <!-- The root element, built on an lv_obj -->
  <view extends="lv_obj" flex_flow="row" width="100%">
    <style name="style_row"/>                                  <!-- always on -->
    <style name="style_row_pressed" selector="pressed"/>       <!-- in the pressed state -->
    <style name="style_danger" enabled="{value > limit}"/>     <!-- on and off as a binding -->
    <style name="style_large" enabled="{size == large}"/>

    <!-- `.` concatenates. Updates when value changes -->
    <lv_label text="{title . ': ' . value}"/>
    <!-- The slot's element: its name matches the slot -->
    <lv_obj name="trailing" hidden="{size == small}"/>
  </view>
</component>
```

An instance. The slot tag is `<component_name-slot_name>`, and it takes normal widget properties:

```xml
<row title="Volume" value="{subject_volume}" size="{subject_volume GT 80 ? large : small}">
  <row-trailing style_bg_color="0xf00">
    <lv_label text="Max"/>
  </row-trailing>
</row>
```

## Syntax

### Names and values

Attributes are `lower_snake_case`. Compound names use `-`: `lv_chart-series`, `style_bg_color-knob-pressed`.

Colors are `0xff0000` or `0xf00`. **Never `#ff0000`.** A value that starts with `#` is read as a legacy constant name, and when there is no such constant the attribute is silently dropped.

`<view>` is the root object of the element and the parent of everything in it. `extends` picks what it is built on: `<view extends="lv_button">` makes the view a button. A component can extend a widget or another component, a widget only a widget, and a screen nothing.

Types of `<prop>` and constants:

- `bool`, `int` (an `int32_t`), `string`, `color` (`0xRRGGBB` or `0xRGB`), `opa` (0-255 or 0-100%)
- `px`, `%` (of the parent, `lv_pct(x)` in C), and `content` (width and height only: fit the children)
- `image`, `font`, `subject`, `style`: a name, looked up in `globals.xml` or the local items
- `enum:<name>`, e.g. `enum:lv_flex_flow`. The options are in the schema folder's `globals.xml`
- Combine with `|`: `type="px|%|content"`

A `<prop>` without a `default` is mandatory. Constants in `<consts>` use one tag per type: `<int>`, `<color>`, `<px>`, `<percentage>`, `<string>`, `<opa>`, `<bool>`.

Arrays are for widgets only, where C code reads them. Items are separated by spaces, and string items are wrapped in `'`. `int[3]` has a fixed length, `string[NULL]` ends with a terminator token (any token, e.g. `grid_dsc[LV_GRID_TEMPLATE_LAST]`), `int[count]` passes the length as a separate C parameter, and `string[]` has neither.

### Expressions

An expression is written as `"{ ... }"`. If it uses only constants, literals and plain props, it is evaluated once, at creation. If it also uses a subject, a variant or a bindable prop, it becomes a binding that updates whenever one of them changes.

- `.` concatenates. Strings use single quotes. The result reaches the attribute as text, so `<lv_label text="{count}"/>` shows `42`.
- Comparisons cannot be chained (`a < b < c`). A ternary can be nested only inside `( )`, and `( )` cannot contain a `.` concatenation.
- No short-circuiting: both sides of `AND` and `OR` are always evaluated.
- `&` and `<` must be escaped in XML, so prefer the keywords `AND`, `OR`, `EQ`, `NE`, `LT`, `LE`, `GT`, `GE`: `hidden="{a GT 10 AND a LE 30}"`. Uppercase only: `and` is an ordinary name.

Where expressions work:

| Where | Example |
|---|---|
| Widget property | `<lv_label hidden="{count == 0}"/>` |
| Component property | `<my_card title="{'Hi ' . name}"/>`. To follow a subject, the prop needs `bindable="true"` |
| Local style property | `<lv_button style_bg_color="{dark ? 0x000 : 0xfff}"/>` |
| Style `enabled` | `<style name="style_error" enabled="{subject_error_cnt != 0}"/>` |
| Event trigger | `<play_timeline_event trigger="{subject_error_cnt == 0}" .../>` |
| Constant, subject or style property value | `<int name="size_large" value="{base_size * 4}"/>`. Only literals and constants |

The last row is read once, when the file is registered, before any instance exists, so props, subjects and variants have no value there yet.

Widget bindings such as `<lv_slider bind_value="subject_1"/>` are usually two-way: dragging writes the subject, and writing the subject moves the slider.

There is no syntax to read a property of another element (`width="slider2.width"`). Use styles, layouts and constants. `name="..."` never binds: it takes a literal or a `{ }` the Editor can resolve at build time.

### Subjects

Subjects are the interface between the UI and the application. Define them in `globals.xml` (global) or in a `<component>` or `<screen>` (local, one per instance):

```xml
<subjects>
  <int name="subject_brightness" value="50" min_value="0" max_value="100"/>
  <string name="subject_user" value="John"/>
</subjects>
```

The types are `int`, `float`, `string`, `color` and `pointer` (the name of an image or font). `int` and `float` take `min_value`/`max_value`, and every write is clamped to them. A `float` subject needs `LV_USE_FLOAT` in `lv_conf.h`, or the generated code does not compile.

A local subject always starts at its declared value and shadows a global of the same name. To let the caller pick the subject, take it as a prop: `<prop name="temp" type="subject"/>`, used as `<room_card temp="subject_kitchen"/>`.

In C a global subject is `extern lv_subject_t * subject_brightness;`, written with `lv_subject_set_int(subject_brightness, 80)`. **Bind, don't call back.** A radio group, a theme switch or a value readout needs no C: write the subject with `<set_subject_event>`, read it with an expression.

### Styles

Styles apply to parts (`main`, `indicator`, `scrollbar`, ...) and states (`default`, `checked`, `pressed`, `scrolled`, `disabled`, ...).

```xml
<!-- Named styles, in globals.xml or in a screen, component or widget.
     Styles are initialized once, so { } here takes only constants and literals -->
<styles>
  <style name="style_base" bg_color="0xeee" radius="{size_sm * 2}">
    <!-- Animates every state change. One transition per style -->
    <transition props="bg_color bg_opa" duration="200" delay="100" easing="ease_in_out"/>
  </style>
  <style name="style_pressed" bg_color="0xaaa" bg_opa="40%"/>
</styles>

<view>
  <style name="style_base"/>
  <style name="style_pressed" selector="scrollbar|pressed"/>   <!-- part|state -->
  <style name="style_warning" enabled="{subject_temp GT 10}"/> <!-- a binding -->
  <!-- Local style property, for one-off values -->
  <lv_slider style_bg_opa-indicator-pressed="80%"/>
  <lv_label style_text_color-pressed="{subject_error ? 0xf00 : 0xaaa}"/>
</view>
```

A transition on the default state is used for every state change, so add one to another state only if it has to differ. To animate properties differently, use several styles.

`enabled` is not a state change, so it never animates. Use one `enabled` per style and selector: with two, the last one wins.

### Variants

Named visual states of a component, declared in `<api>`, as in the [example](#example). A variant is a local subject under the hood, so it is per instance and can be used in bindings. Set it on the instance with a literal or an expression: `tone="{subject_level > 100 ? danger : normal}"`.

A variant can only be compared with `==`, `!=`, `EQ` or `NE` (either order) to something that evaluates to one of its own options: `size == large`, `size == (x GT 9 ? large : small)`. The option name is looked up in that variant, so two variants may share an option name. Any other use (arithmetic, `<`, `>`, `!`, as a value) is an error, and a bare option name elsewhere is just a word.

From C, set it with the generated `row_set_size(obj, ROW_SIZE_LARGE)`. Reordering `options` breaks already exported C.

### Previews

`<previews>` lets the Editor show a component or widget on its own, in the sizes and on the backgrounds it is used with. They are not exported to C. A screen has none: it uses the displays in `project.xml`.

```xml
<previews>
  <preview name="small_dark" width="240" height="240" style_bg_color="0x333" style_pad_all="32"/>
</previews>
```

### Animations

```xml
<animations>
  <timeline name="timeline_load">
    <animation prop="translate_x" target="self" start="-30" end="0" duration="500" easing="ease_out"/>
    <animation prop="opa" target="label" start="0" end="255" duration="500" delay="200"/>
    <include_timeline target="icon" timeline="show_up" delay="300"/>  <!-- icon's own timeline -->
  </timeline>
</animations>
```

`target="self"` is the view. Any other target is matched against a child's `name`. An `<animation>` needs `prop`, `target`, `start` and `end`, and `duration` defaults to 1000 ms. `selector` picks the part and state, as on a style. Only properties LVGL can interpolate work: numbers, `opa` and colors. Enums, bools, fonts and image sources cannot be animated.

`easing` (on `<animation>` and `<transition>`) is `linear` (default), `ease_in`, `ease_out`, `ease_in_out`, `overshoot`, `bounce`, `step`, `bezier(x1 y1 x2 y2)` with `x` in `0..1`, or a callback registered with `lv_xml_register_easing_cb()`.

### Events

Events are children of a widget. `trigger` is either:

- an event name: `clicked` (the default), `value_changed`, `long_pressed`, ... The full list is the `lv_event` enum in the schema folder's `globals.xml`.
- an expression. The action runs on every false-to-true change, and at creation if it is already true. Without a subject it is evaluated once: true runs the action at creation, false attaches nothing, and any other result is used as an event name: `trigger="{compact ? long_pressed : clicked}"`.

```xml
<event_cb callback="my_handler" trigger="clicked" user_data="some_string"/>
<screen_load_event screen="settings" anim_type="fade_in" duration="300"/>   <!-- permanent screen -->
<screen_create_event screen="about" trigger="long_pressed"/>                <!-- any other screen -->
<set_subject_event subject="subject_open" value="{!subject_open}"/>         <!-- toggle -->
<set_subject_event subject="subject_vol" value="{subject_vol - 5}"/>        <!-- decrement -->
<play_timeline_event timeline="timeline_load" target="self" trigger="{subject_err GT 10}"/>
<play_timeline_event timeline="timeline_load" target="self" trigger="{subject_err LE 10}" reverse="true"/>
```

`<play_timeline_event>` plays a timeline of its `target`: `self`, or a named child that defines it. `reverse` and `delay` are optional. `trigger="{true}"` starts it at creation.

`permanent` on a `<screen>` defaults to `false`. A permanent screen is created once at startup and loaded with `screen_load_event`. Any other screen is created with `screen_create_event`, and deleted when another screen replaces it.

`set_subject_event` re-evaluates a `{ }` value on every fire, and the subject's `min_value`/`max_value` clamp it. A bare literal is written as it is. For `event_cb` see [Calling C callbacks](#calling-c-callbacks).

### Images

Register images in the `<images>` block of `globals.xml`, then use the name. `<data>` is compiled into the firmware, `<file>` is loaded from a file system at runtime. Both point at a **PNG**.

```xml
<images>
  <!-- SVG or JPEG to PNG, before <data> and <file> run, so `dest` need not exist yet.
       `width`, `height` or `scale`; a missing axis keeps the aspect ratio.
       `color_format` is required. rgb565 is opaque: keep transparency with argb8888 or rgb565a8 -->
  <convert src="images/icons/home.svg" dest="images/icons/home.png" width="24" color_format="argb8888"/>
  <data name="icon_home" src_path="images/icons/home.png" color_format="argb8888"/>
  <file name="avatar" src_path="images/avatar1.png"/>
</images>
```

Use them as `<lv_image src="icon_home"/>` or `style_bg_image_src="icon_home"`. The color formats are `i1`-`i8`, `a1`-`a8`, `rgb565`, `rgb565a8`, `rgb888` and `argb8888`.

- **SVG icons:** many icon sets use `currentColor`, which `<convert>` renders as nothing. Replace it with a real color in the SVG first.
- **One-color icons:** `a8` takes 1 byte per pixel, `argb8888` takes 4. Set the color with `style_image_recolor` and `style_image_recolor_opa="100%"`.

### Fonts

Register fonts from TTF files in the `<fonts>` block of `globals.xml`. `<bin>` renders the glyphs to bitmaps in one size. `<tiny_ttf>` renders from the TTF at runtime and works on MCUs too. `<freetype>` does the same for MPUs. `as_file="false"` compiles the font into the firmware, `as_file="true"` loads it from a file.

```xml
<fonts>
  <bin name="font_body" src_path="fonts/Montserrat-Regular.ttf" size="16" bpp="4"
       range="0x20-0x7F" symbols="°" as_file="false"/>
  <tiny_ttf name="font_cjk" src_path="fonts/NotoSansSC.ttf" size="24" as_file="false"/>
</fonts>
```

Use them as `text_font="font_body"` in a style or `style_text_font="font_body"` on an element. `range` and `symbols` pick the glyphs of a `<bin>` font. `lv_fallback="<other_font>_data"` looks up missing glyphs in another `<bin>` font: the value is that font's `name` with `_data` added.

A variable font, such as `Inter[opsz,wght].ttf`, works in `<bin>` only at its default weight. Make one static TTF for each weight you need (needs `pip install fonttools`):

```bash
python3 -m fontTools varLib.instancer "Inter[opsz,wght].ttf" wght=600 opsz=16 -o fonts/Inter-SemiBold.ttf
```

### Translations

```xml
<!-- translations.xml -->
<translations languages="en de hu">
  <translation tag="dog" en="The dog" de="Der Hund" hu="A kutya"/>
</translations>
```

`<lv_label translation_tag="dog"/>` makes the label follow the active language. The application sets it with `lv_translation_set_language("de")`. Missing translations fall back as in [LVGL's translation module](https://lvgl.io/docs/open/main-modules/translation). For Chinese, Japanese or Korean prefer a `<tiny_ttf>` font, which loads any glyph from one TTF. With `<bin>` fonts, chain one font per language with `lv_fallback`.

### Targets

`<targets>` in `project.xml` lists the hardware the UI is built for. `if_target` then includes a block only for the named targets, so one project can ship different assets, styles or views per display.

```xml
<!-- project.xml -->
<project name="my_ui" lvgl_version="9.6.0">
  <targets>
    <target name="large"><display width="800" height="480"/></target>
    <target name="small"><display width="480" height="320"/></target>
  </targets>
</project>

<!-- globals.xml: the specific block first, the one without if_target last -->
<consts if_target="large">
  <int name="icon_size" value="24"/>
</consts>
<consts>
  <int name="icon_size" value="16"/>
</consts>
```

`if_target` works on `<images>`, `<fonts>`, `<styles>`, `<consts>` and `<view>`. Name several targets as `if_target="large|medium"`. A component can have several `<view>`s with `if_target`. A screen has only one, so to change a screen's layout per target, put the layout in a component.

**For each name, the first matching definition wins, and a block with no `if_target` matches every target.** So the unconditional definition of a name has to come after the specific ones. Put it earlier and it captures every target, without any error. A plain block with other names, for example the `<convert>`s of all the sizes, can come first. Read [Targets](https://lvgl.io/docs/pro/syntax/targets) before using it on a view.

### Legacy elements

Still supported, and common in older projects. Prefer the current form in new XML:

| Legacy | Current |
| --- | --- |
| `$prop`, `#const` | `{prop}`, `{const}`, except in `<convert>` (see below) |
| `<bind_style name="s" subject="x" ref_value="1"/>` | `<style name="s" enabled="{x == 1}"/>` |
| `<bind_style_prop prop="bg_color" subject="x" .../>` | an expression on a local style property |
| `<bind_flag_if_eq subject="x" flag="hidden" ref_value="0"/>` | `hidden="{x == 0}"` |
| `<bind_state_if_gt subject="x" state="checked" ref_value="30"/>` | `checked="{x > 30}"` |
| `<subject_set_int_event>`, `<subject_toggle_event>`, `<subject_increment_event>` | `<set_subject_event value="{...}"/>` |

The attributes of `<convert>` take a literal value or `#const`. `{const}` fails validation there.

`bind_flag_*` takes a `flag`, `bind_state_*` takes a `state`, and both come in `if_eq`, `if_not_eq`, `if_gt`, `if_ge`, `if_lt`, `if_le`. The old subject events take an event name in `trigger`, never a condition, and `<subject_increment_event>` is the only one with `rollover`.

## Adding custom C code

Prefer XML. Use C only for what XML cannot do, or does with much more effort: hardware, files, the network, custom drawing, complex logic.

### Calling C callbacks

`<event_cb callback="my_cb" user_data="..."/>` calls `void my_cb(lv_event_t * e)`. Write it in `<project>.c`, or in a file you add to `user_config.cmake`. The firmware must define every callback. Run `lvglpro compile .` after you change one, or the preview runs the old C.

- `lv_event_get_current_target(e)` is the element that contains the `<event_cb>`.
- `lv_event_get_user_data(e)` is the `user_data` string, or `NULL`.
- `lv_obj_find_by_name(obj, "chart")` finds a child with `name="chart"`.

**Run C once, at creation**, for example to start a timer or set something XML cannot: `trigger="{true}"` calls the callback when the screen or component is created. It runs where the `<event_cb>` stands, so only the elements above it exist. Put it last:

```xml
<view>
  <lv_chart name="chart"/>
  <event_cb trigger="{true}" callback="my_view_init"/>
</view>
```

```c
void my_view_init(lv_event_t * e)
{
    lv_obj_t * chart = lv_obj_find_by_name(lv_event_get_current_target(e), "chart");
    /* Your code */
}
```

There is no real LVGL event behind a `{ }` trigger, so do not read `lv_event_get_code(e)` there. The current target and the user data are set.

### Writing a widget

1. Write `widgets/<name>/<name>.xml` with a `<widget>` root. Start it with a comment that says what the widget does and why it is in C. Give every `<prop>` a `help`, and add `<previews>`. The XML is the only place that describes the widget. No theme is applied to a widget, so set every style it needs: a `style_bg_color` shows nothing without `style_bg_opa="100%"`.
2. Run `lvglpro generate .`. It creates `<name>.c`, `<name>.h` and `<name>_xml_parser.c` once, and keeps them on later runs. The `*_gen.*` files are rewritten each time.
3. In `<name>.c`, write the body of each setter, such as `<name>_set_count()`: the generated ones are empty. Add extra code in `<name>_constructor_hook()`.
4. In `<name>_xml_parser.c`, map each prop in the loop of `<name>_xml_apply()`:
   `if(lv_streq("count", name)) <name>_set_count(item, lv_xml_atoi(value));`
   Without this line the preview, `screenshot` and the tests ignore the attribute, while the exported C calls the setter. The two differ, with no warning.
5. Run `lvglpro compile .` after every change in the C files. Without it the preview runs the old C.

### Using the UI in an application

See [Using exported C code](https://lvgl.io/docs/pro/integration/using-exported-c-code). Take the C names from the generated `<project>_gen.h`, not from the XML.

- Call `<project>_init(asset_path)` after `lv_init()` and after the display is created.
- Init does not load a screen. Load a permanent screen with `lv_screen_load(<screen>)`, and any other with `lv_screen_load(<screen>_create())`.
- From LVGL v9.6, subjects are pointers: `lv_subject_set_int(subject_volume, 50)`, not `&subject_volume`. In v9.5 they need the `&`.
- These options are off by default in `lv_conf.h`. Every project needs `LV_USE_OBJ_NAME`. `translations.xml` needs `LV_USE_TRANSLATION`, a `<float>` subject `LV_USE_FLOAT`, a `<tiny_ttf>` font `LV_USE_TINY_TTF`, and a PNG loaded from a file `LV_USE_LODEPNG`.

## Verifying

### In the Editor

The preview updates as you type. **Ctrl+E** exports the C code, **Ctrl+B** exports and recompiles it, and **F5** builds and starts the simulator in VS Code.

### With the CLI

The CLI is an npm package, not part of this project. It needs Node 24 or newer. Install it once with `npm install --global @lvgl/lvglpro`. If you cannot install it, run it with `npx -y -p node@24 -p @lvgl/lvglpro lvglpro <command>`.

**`validate` works without a login or a token** while the project has up to 10 XML files (CLI v2.2.1 or newer). `project.xml`, `globals.xml` and `translations.xml` count too. So always validate before you answer, also in a chat window where you can run commands.

For a larger project and for the other commands, the user signs in or uses a license. `new-project` and `validate` need no EULA acceptance, but signing in includes accepting the EULA, so ask the user to run `lvglpro login` themselves: it sends a one-time code to their email. Signing in is free for evaluation and non-commercial use. The free use has a daily quota of commands, which resets at 00:00 UTC. With a license, set `LVGLPRO_CLI_TOKEN` to the license token, or pass `--token`. A token is used instead of the login. Prefer the environment variable, so the token stays out of shell history and logs, and never commit it.

```bash
lvglpro validate   . --errorlimit 25
lvglpro generate   .
lvglpro compile    .
lvglpro screenshot . screens/<your_screen>.xml --out /tmp/shot.png --delay 200
lvglpro run-all-tests .
```

`lvglpro whoami` shows whether the CLI uses a login or a token. `lvglpro <command> --help` lists the options.

`screenshot` runs the exported C, and builds it only when there is no build yet. So run `generate` and `compile` first, or it shows the previous build without a warning. It also takes `--target <name>` (default: the first target in `project.xml`) and `--language <code>`.

After each screenshot, check:

- No scrollbar is visible.
- No shadow, outline, or slider or arc knob is cut off.
- Items of different heights in a row are centered.
- Nothing overlaps.

If the screen has a load animation, take one more screenshot during it, with `--delay` at about half the timeline. An animation can move children out of their parents.

A cut-off shadow or knob is easy to miss at 1:1. Scale the screenshot up 2x without smoothing, and look at that image (needs `pip install pillow`):

```bash
python3 -c "from PIL import Image; i = Image.open('/tmp/shot.png'); i.resize((i.width * 2, i.height * 2), Image.NEAREST).save('/tmp/shot_x2.png')"
```

`run-all-tests` and `run-test` compile the project themselves, but from the exported C, so run `generate` first.

### In the simulator

`sim/` builds the project into a desktop program. Run it from the project root, so the `A:` asset paths resolve:

```bash
cmake -S sim -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
cmake --build build --target run
```

To show another screen, edit the `lv_screen_load(...)` line in `sim/main.c`. `-DENABLE_ASAN=AUTO` turns on AddressSanitizer where the toolchain supports it. A memory error then stops the program with a stack trace: that is the tool working, not a broken build.

### Tests

A test is XML in `tests/`, named `test_<what_it_checks>.xml`, for example `test_slider_drag.xml`. It has a `<test>` root with the same `<consts>`, `<styles>` and `<view>` as a component, plus `<steps>`. Usually the view extends a real screen. To test one component, put it in a `<view>` of its own instead. Tests run on the first target in `project.xml`.

```xml
<test>
  <view extends="screen_main"/>
  <steps>
    <!-- Set every subject the checks depend on, instead of relying on globals.xml -->
    <subject_set subject="subject_theme_dark" value="0"/>
    <wait ms="50"/>
    <screenshot_compare path="theme_light.png"/>
    <click_at x="436" y="30"/>
    <wait ms="100"/>
    <subject_compare subject="subject_theme_dark" value="1"/>
  </steps>
</test>
```

The steps are `click_at` (`x`, `y`), `click_on` (`name`), `move_to` (`x`, `y`), `press`, `release`, `wait` (`ms`, LVGL keeps running), `freeze` (`ms`, LVGL's time stops), `subject_set`, `subject_compare`, `set_language` (`name`) and `screenshot_compare` (`path`). `subject_set` and `subject_compare` work on `int` and `string` subjects only.

Put a short `wait` after every pointer step. `move_to` only updates the position, and LVGL needs a tick to read it: a `press` in the same instant lands at the old position, and a drag silently does nothing.

A missing reference screenshot is created on the first run. A failed one is saved next to it with an `_err` suffix: look at it before you change the test. Run one test with `lvglpro run-test . tests/test_slider_drag.xml`.

## Authoring tips

- **Start from `globals.xml`.** A raw `8` or `0x1E232E` in a view is almost always a constant that exists.
- **Keep files small.** If a component does two things, or its `<view>` nests more than about three levels deep, split it. Repeated markup should be a component.
- **Extend instead of wrapping.** For one styled widget, write `<view extends="lv_label" style_text_font="font_h3"/>`, not a container with one child.
- **Named styles for anything reused**, local style properties for one value on one element.
- **Lay out with flex or grid.** `width="100%"`, `height="content"` and `flex_grow` survive a font change and another display size. Fixed `x`/`y` do not. To center with flex, also set `style_flex_track_place="center"`.
- **Give every `<prop>` a `help` and a sensible `default`**, and every component a `<previews>` block.
- **Name only what is referenced:** animation targets, slots, `click_on` in a test, C lookups.
- **Comment the XML** to mark large blocks and to explain what is not obvious.

| What | How | Example |
| --- | --- | --- |
| File, and so the tag | `lower_snake_case.xml` | `list_item.xml` used as `<list_item/>` |
| Style | `style_` prefix, state last | `style_card`, `style_card_pressed` |
| Subject | `subject_` prefix | `subject_brightness` |
| Timeline | `timeline_` prefix | `timeline_load` |
| Test file | `test_` prefix | `tests/test_slider_drag.xml` |
| Constant | what it means, not what it is worth | `space_md`, `color_dark_panel` |
| Property, variant, slot | what it is, from the caller's side | `title`, `size`, `body` |

## Common mistakes

- A color written as `#ff0000`: silently dropped. Write `0xff0000`.
- A prop or a subject in a `<style>`: styles are initialized before any instance exists. Use a local style property.
- A `{ }` expected to update, when it reads no subject, variant or bindable prop.
- A plain prop expected to update inside a binding: it is read once at creation. Make it `bindable="true"`.
- `set_subject_event` with a bare `value` that has to be re-evaluated on every fire: use `{ }`.
- `screen_load_event` on a screen that is not `permanent="true"`.
- A CSS or Figma shadow blur copied to `shadow_width`: the shadow comes out too small. Start with about twice the blur, then compare a screenshot.
- `translate_x` or `translate_y` animated inside a parent that can scroll: the moved child makes the content larger, so a scrollbar shows during the animation. Set `scrollable="false"` on the parent.
- A shadow, an outline, or a slider or arc knob inside a parent that is only as large as its content: the parent clips it. Set `overflow_visible="true"` and an `ext_draw_size` as large as the part that sticks out (for example `ext_draw_size="32"` for a large shadow) on the parent. The grandparent can still clip it, so check each parent up the tree and set both there too, until one is large enough to hold the part.
