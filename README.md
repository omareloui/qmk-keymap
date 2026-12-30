# QMK Keymap

Personal [QMK](https://qmk.fm) userspace for my [ZSA Voyager](https://www.zsa.io/voyager) inspired from [getreuer](https://github.com/getreuer/qmk-keymap)'s keymaps.

## Keyboard

- **Board:** ZSA Voyager (`zsa/voyager`)
- **Pointing device:** [ZSA Navigator](https://www.zsa.io/navigator) trackball on the right half
- **Base layout:** [Magic Sturdy](https://github.com/Ikcelaks/keyboard_layouts/blob/main/magic_sturdy/magic_sturdy.md) with [getreuer's mods](https://getreuer.info/posts/keyboards/alt-layouts/index.html#magic-sturdy)

## Layout

[![Voyager keymap layout](keyboards/zsa/voyager/keymaps/omareloui/draw.svg)](keyboards/zsa/voyager/keymaps/omareloui/draw_keymap.yaml)

Layers, in order:

| Layer       | Purpose                                                                                      |
| ----------- | -------------------------------------------------------------------------------------------- |
| `STRDY`     | Base alpha layer (home row mods for Shift/Ctrl/Alt/GUI + layer taps)                         |
| `GAME`      | Flat WASD-friendly layer for gaming                                                          |
| `NAVIGATOR` | Trackball layer: mouse buttons, scroll modes, CPI control (auto-enabled on trackball motion) |
| `SYM`       | Symbols                                                                                      |
| `NAV`       | Navigation, window/tab switching, text selection helpers                                     |
| `NUM`       | Numpad-style numbers and math operators                                                      |
| `WIN`       | Media keys, RGB matrix controls, window management (macOS-style GUI combos)                  |
| `FUN`       | Function keys, reboot                                                                        |
| `EXT`       | Extra: clipboard ops, Unicode input, mouse jiggler, mouse keys                               |

Home row mods use **Chordal Hold**, **Permissive Hold** and a per-key **tapping term**.

### Navigator trackball

The [ZSA Navigator](https://www.zsa.io/navigator) trackball sits on the right half, so the `NAVIGATOR` layer puts all mouse controls on the **left** half, leaving the right hand on the ball.

- **Entering:** moving the trackball turns `NAVIGATOR` on ([`zsa/automouse`](https://github.com/zsa/qmk_modules)) and it drops back to the base layer after 5 s idle. `EXIT`/`NAVGTR` (`TT(NAVIGATOR)`, left Backspace position and right top corner) also controls it manually:
  - **Tap:** toggle the layer on/off for good.
  - **Hold:** layer on while held; if it was already on, the press turns it off instead.
- **Passing through:** tapping any empty key on `NAVIGATOR` exits the layer and sends that key's base-layer tap keycode, so typing can start straight away.
- **Buttons** (on the left home row, under the fingers):

  | Key                          | Tap                             | Hold  |
  | ---------------------------- | ------------------------------- | ----- |
  | Index (`D` position)         | Left click                      | `NAV` |
  | Middle (`R` position)        | Middle click                    | Shift |
  | Ring (`T` position)          | Right click                     | `SYM` |
  | Top row index (`C` position) | Left click (drag)               | –     |
  | Bottom row (`X`, `K`, `G`)   | ⌘+click, ⌘+right click, ⎈+click | –     |

- **Scroll & precision:** scroll (`NVGTR_SCRL`, mouse + ↕ icon: hold to scroll with the ball), scroll lock (`NVGTR_VSCRL`, mouse + ↕ + lock icon: toggles vertical scrolling), `AIM` (hold for slow, precise movement), `TURBO` (hold for fast movement).
- **Speed:** `CPI+` / `CPI−` / `CPI⟲` (reset) on the right home row, which double as `NUM` / Shift / `SYM` on hold.
- **Other keys:** web back/forward on the left thumbs, `EXT` on the left pinky, right-hand mods (`⎈`, `⎇`, `⌘`) and `WIN`.
- **Combos:** `K`+`J` positions → Esc and `K`+`G` positions → Enter, same as on the base layer.
- **Smooth scroll:** `NVGTR_SCRL` replaces the module's `DRAG_SCROLL` and sends high-resolution wheel units (1/120 notch) instead of whole notches, so scrolling is continuous like a touchpad. Speed is `HIRES_DRAG_SCROLL_COUNTS_PER_NOTCH` in `config.h` (lower = faster). Needs the [`qmk_firmware` patch](#configuring-qmk).
- **Config** (`config.h`): `NAVIGATOR_TRACKBALL_ROTATION 20`, `NAVIGATOR_TRACKBALL_CPI 30`, `AUTOMOUSE_LAYER 2` (must match `NAVIGATOR`'s index in `enum layers`), `AUTOMOUSE_TIMEOUT_TRACKBALL 5000`.

### Magic keys

#### Magic Keys in Base Layer

|     |              |              |              |              |              |              |              |              |              |              |              |              |              |
| --- | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ | ------------ |
| key | <kbd>A</kbd> | <kbd>O</kbd> | <kbd>U</kbd> | <kbd>E</kbd> | <kbd>C</kbd> | <kbd>D</kbd> | <kbd>G</kbd> | <kbd>P</kbd> | <kbd>Y</kbd> | <kbd>K</kbd> | <kbd>L</kbd> | <kbd>R</kbd> | <kbd>S</kbd> |
| ★   | <kbd>O</kbd> | <kbd>A</kbd> | <kbd>E</kbd> | <kbd>U</kbd> | <kbd>Y</kbd> | <kbd>Y</kbd> | <kbd>Y</kbd> | <kbd>Y</kbd> | <kbd>P</kbd> | <kbd>J</kbd> | <kbd>k</kbd> | <kbd>L</kbd> | <kbd>K</kbd> |
| ⟲   | <kbd>N</kbd> | <kbd>N</kbd> | <kbd>N</kbd> | <kbd>N</kbd> | <kbd>N</kbd> | <kbd>N</kbd> | <kbd>N</kbd> | <kbd>N</kbd> |              |              |              |              |              |

|     |               |                |                |                 |                |                           |                           |                           |
| --- | ------------- | -------------- | -------------- | --------------- | -------------- | ------------------------- | ------------------------- | ------------------------- |
| key | <kbd>I</kbd>  | <kbd>Q</kbd>   | <kbd>M</kbd>   | <kbd>T</kbd>    | <kbd>␣</kbd>   | <kbd>⇧</kbd>+<kbd>I</kbd> | <kbd>N</kbd>              | <kbd>⇧</kbd>+<kbd>N</kbd> |
| ★   | <kbd>ON</kbd> | <kbd>UEN</kbd> | <kbd>ENT</kbd> | <kbd>MENT</kbd> | <kbd>THE</kbd> | <kbd>'</kbd>              | <kbd>⇧</kbd>+<kbd>N</kbd> | <kbd>N</kbd>              |
| ⟲   | <kbd>S</kbd>  | <kbd>C</kbd>   | <kbd>S</kbd>   | <kbd>S</kbd>    | <kbd>N</kbd>   | <kbd>M</kbd>              |                           |                           |

So <kbd>⇧</kbd>+<kbd>I</kbd> <kbd>★</kbd> <kbd>⟲</kbd> types `I'm`, and <kbd>N</kbd> <kbd>★</kbd> flips between next/previous search result in Vim. With Alt held, <kbd>★</kbd> after <kbd>U</kbd>/<kbd>O</kbd>/<kbd>N</kbd>/<kbd>I</kbd> sends Alt+<kbd>O</kbd>/<kbd>U</kbd>/<kbd>I</kbd>/<kbd>N</kbd>.

#### Magic Keys in Symbols Layer

|     |              |              |              |                |               |               |                                                                                                                                               |
| --- | ------------ | ------------ | ------------ | -------------- | ------------- | ------------- | --------------------------------------------------------------------------------------------------------------------------------------------- |
| key | <kbd>(</kbd> | <kbd>[</kbd> | <kbd><</kbd> | <kbd>.</kbd>   | <kbd>=</kbd>  | <kbd>!</kbd>  | <kbd>+</kbd>, <kbd>-</kbd>, <kbd>\*</kbd>, <kbd>%</kbd>, <kbd>\|</kbd>, <kbd>^</kbd>, <kbd>~</kbd>, <kbd>$</kbd>, <kbd>\_</kbd>, <kbd>:</kbd> |
| ★   | <kbd>)</kbd> | <kbd>]</kbd> | <kbd>></kbd> | <kbd>./</kbd>  | <kbd>==</kbd> | <kbd>==</kbd> | <kbd>=</kbd>                                                                                                                                  |
| ⟲   |              |              |              | <kbd>../</kbd> |               |               |                                                                                                                                               |

|     |                           |                             |                    |                  |                    |
| --- | ------------------------- | --------------------------- | ------------------ | ---------------- | ------------------ |
| key | <kbd>"</kbd>              | <kbd>`</kbd>                | <kbd>#</kbd>       | <kbd>&</kbd>     | <kbd>@</kbd>       |
| ★   | <kbd>""\<cursor>"""</kbd> | <kbd>``↵\<cursor>↵```</kbd> | <kbd>include</kbd> | <kbd>nbsp;</kbd> | <kbd>USRNAME</kbd> |
| ⟲   |                           |                             |                    |                  | <kbd>.com</kbd>    |

### Legend

The diagram uses glyphs instead of raw keycode names (mapped in `draw_config.yaml`'s `qmk_keycode_map`). Reference for reading it:

| Symbol       | Meaning                        |
| ------------ | ------------------------------ |
| <kbd>★</kbd> | Magic key                      |
| <kbd>⟲</kbd> | Repeat Key                     |
| <kbd>⎈</kbd> | Ctrl (left/right)              |
| <kbd>⇧</kbd> | Shift (left/right)             |
| <kbd>⎇</kbd> | Alt (left/right)               |
| <kbd>⌘</kbd> | GUI / Super / Cmd (left/right) |
| <kbd>⇪</kbd> | Caps Word                      |
| <kbd>⇞</kbd> | Page Up                        |
| <kbd>⇟</kbd> | Page Down                      |
| <kbd>↖</kbd> | Home                           |
| <kbd>↘</kbd> | End                            |
| <kbd>⧉</kbd> | Copy                           |
| <kbd>✂</kbd> | Cut                            |
| <kbd>⎘</kbd> | Paste                          |
| <kbd>⎁</kbd> | Select All                     |
| <kbd>⎀</kbd> | Select Line                    |
| <kbd>⟾</kbd> | Select Word Forwards           |
| <kbd>⟽</kbd> | Select Word Backwards          |
| <kbd>⎌</kbd> | Undo                           |
| <kbd>⎙</kbd> | Print screen                   |
| <kbd>⌕</kbd> | Search selected in new tab     |
| <kbd>⇦</kbd> | Browser back                   |
| <kbd>⇨</kbd> | Browser forward                |

The trackball drawn between the halves on every layer is the Navigator, mounted on the inner edge of the right half, and the shape around the keys is the Voyager's body. The diagram is drawn with [my fork of keymap-drawer](https://github.com/omareloui/keymap-drawer), which adds the `trackballs` and `draw_board` options used in `draw_config.yaml` (set `draw_board: false` to show only the keys); the upstream CLI and the [web app](https://keymap-drawer.streamlit.app/) don't support them yet and silently ignore them. To regenerate it locally:

```sh
pip install "git+https://github.com/omareloui/keymap-drawer@main"
cd keyboards/zsa/voyager/keymaps/omareloui
keymap -c draw_config.yaml draw draw_keymap.yaml -o draw.svg
```

## Modules

Community modules pulled in via `.gitmodules` and declared in `keymap.json`:

**From [getreuer/qmk-modules](https://github.com/getreuer/qmk-modules):**

- **Sentence Case** – auto-capitalizes the first letter after sentence-ending punctuation
- **Custom Shift Keys** – per-key alternate output when shifted, restricted to the layers in `CUSTOM_SHIFT_KEYS_LAYER_MASK` (`config.h`)
- **Select Word** – smarter word/line selection helpers (`SELWORD` / `SELWBAK` / `SELLINE`)
- **Lumino** – opinionated RGB matrix lighting control scheme (`LUM_CYC`)
- **PaletteFx** – RGB matrix effects/palettes, all effects and palettes enabled
- **Mouse Turbo Click** – auto-repeating mouse clicks (`TURBO`, used on the `GAME` layer)
- **Cyclotab** – tab/window switching with a single key

**From [zsa/qmk_modules](https://github.com/zsa/qmk_modules):**

- **Navigator Trackball** – ZSA's official trackball driver; turbo/aim/drag-scroll, vertical scroll toggle and CPI keys live on the [`NAVIGATOR` layer](#navigator-trackball)
- **Automouse** – switches to the `NAVIGATOR` layer on trackball motion and back after 5 s idle

**Own module (`modules/omareloui/xcase`):**

- **XCase** – converts the following typed word into `camelCase`, `PascalCase`, `snake_case`, `kebab-case`, `Title Case`, or `path/case` on demand

## Other notable features

- **Combos** (`COMBO_ENABLE`) for punctuation and home-row-mod letter pairs
- **Autocorrect** with a custom dictionary (`autocorrection_dict.txt` / generated `autocorrect_data.h`)
- **Repeat Key** and **Layer Lock** for one-shot key repeats and stuck-on layers
- **Dynamic Macros** (nesting disabled)
- **Mouse keys** with a jigger keycode (`JIGGLE`, gated behind `ENABLE_MOUSE_JIGGLER`) to keep a session alive
- A handful of personal macros (email/username/ID snippets, symbol pairs, Magic-key expansions) implemented in `keymap.c`
- **Takt telemetry** over Raw HID for my typing trainer — see [below](#takt-telemetry)

## Takt telemetry

[Takt](https://takt.omareloui.com) is my typing-practice app. When it has the keyboard open over WebHID and asks for it, the firmware reports every key event (`takt_telemetry.{c,h}`): physical row/col, pressed/released, layer, class (plain, magic, repeat, combo, mod-tap, layer-tap), tap count / hold, tapping term and firmware timestamp. Each key is reported twice, once raw from the matrix and once after QMK resolves tap/hold and combos, so Takt can show e.g. a home row mod that fired as a hold when a tap was meant.

It's **off by default**. Takt turns it on with an enable report and keeps it alive with a heartbeat; it switches off on a disable report, 3 s without a heartbeat (page closed), 10 min without a key event, or USB suspend. While off, the hooks just check one bool, so typing is unaffected.

**Disabling it entirely:** set this in `rules.mk` and rebuild:

```make
TAKT_TELEMETRY_ENABLE = no
```

That drops `takt_telemetry.c` and Raw HID from the build, and the hooks in `keymap.c` (wrapped in `#ifdef TAKT_TELEMETRY_ENABLE`) are left out.

> `takt_telemetry.c` defines `raw_hid_receive`, so it can't be built together with VIA (or anything else that defines it). Disable it as above if you enable VIA.

## Configuring QMK

1. Install and set up the QMK CLI if you haven't already — see the [QMK docs](https://docs.qmk.fm/#/newbs).
2. Fork and clone this repository.
3. Point QMK at this userspace:

   ```sh
   qmk config user.overlay_dir="$(realpath qmk-keymap)"
   ```

4. (Optional) list or manage build targets:

   ```sh
   qmk userspace-list
   qmk userspace-add -kb zsa/voyager -km omareloui
   qmk userspace-remove -kb zsa/voyager -km omareloui
   ```

   The `zsa/voyager` + `omareloui` target is already declared in `qmk.json`, so this is only needed if you add more keymaps.

5. Patch `qmk_firmware` for smooth (high-resolution) scrolling. Run this from inside the cloned repo:

   ```sh
   git -C "$(qmk env QMK_HOME)" apply "$(realpath patches/qmk_firmware-hires-scroll-set-report.patch)"
   ```

   Stock QMK on ChibiOS rejects the host's `SET_REPORT` on the mouse interface. Linux uses that request to turn on the wheel's resolution multiplier, so without the patch every 1/120 unit counts as a full notch.

   Re-apply after anything that resets `qmk_firmware` (`git pull`, `qmk setup`), and undo it with `git apply -R`. If you skip the patch, comment out `POINTING_DEVICE_HIRES_SCROLL_ENABLE` in `config.h` to go back to stepped scrolling.

## Building

**Locally**, from inside the cloned repo:

```sh
qmk config user.overlay_dir="$(realpath .)"
qmk compile -kb zsa/voyager -km omareloui
# or
make zsa/voyager:omareloui
# or, to build every target listed in qmk.json:
qmk userspace-compile
```

This pulls in the `modules/getreuer` and `modules/zsa` submodules automatically — run `git submodule update --init --recursive` first if you cloned without `--recurse-submodules`.

You can use `git submodule update --remote --recursive` to pull in updates from the upstream `getreuer/qmk-modules` repo and my `zsa/qmk_modules` fork.

There's also a `.devcontainer` (based on `ghcr.io/qmk/qmk_cli`) if you'd rather build inside VS Code / Codespaces without installing the toolchain locally.

**Via GitHub Actions:**

1. Enable Actions on your fork.
2. Push to `main` (or trigger the workflow manually).
3. `build_binaries.yaml` runs the reusable `qmk_userspace_build` / `qmk_userspace_publish` workflows against `qmk/qmk_firmware@develop`.
4. Grab the compiled `.bin`/`.uf2` from the fork's **Releases** tab once the run finishes.

## Flashing

1. Put the Voyager into bootloader mode (via [ZSA's Wally tool](https://www.zsa.io/flash) or the key combo for your layout).
2. Flash with QMK directly:

   ```sh
   qmk flash -kb zsa/voyager -km omareloui
   ```

3. Alternatively, drag-and-drop the built firmware file using Wally, or use the ZSA online flasher if you built via GitHub Actions.
4. Repeat for both halves if your firmware/EEPROM settings require it.

## License

GPL-2.0, consistent with QMK firmware itself. See `LICENSE`.
