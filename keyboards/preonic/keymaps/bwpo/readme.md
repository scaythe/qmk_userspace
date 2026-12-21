# bwpo keymap for the Preonic rev3

A BÉPO-based layout for a 5×12 ortholinear grid, with direct access to the
digits and to the symbols of the BÉPO digit row on the home row.

`bwpo.kle.json` shows the keys of the BWPO layer and of its NavNum and Function
layers, with the characters that the `bwpo(ortho)` keyboard layout of the host
turns them into. To view it, paste its content in the Raw data tab of
[keyboard-layout-editor](https://www.keyboard-layout-editor.com).

## Flashing

`mise run flash:preonic` shows the commit and the date of the latest GitHub
release of this repository, and asks for confirmation. It then downloads the
firmware from this release, waits until the Preonic is in bootloader mode, and
flashes it.

With `--local`, `mise run flash:preonic` flashes the locally compiled firmware,
`preonic_rev3_bwpo.bin` at the root of the repository, instead of the release.
The task shows the modification date of this file before it asks for
confirmation.

With `--yes` or `-y`, `mise run flash:preonic` flashes without asking for
confirmation.

The task flashes the Preonic with the `dfu-util` of the `ghcr.io/qmk/qmk_cli`
container image. Without `--local`, the task also needs `gh` authenticated on
GitHub. mise installs `gh`, and the `nu` that runs the task, from the `[tools]`
section of `mise.toml`. To flash without root, the host needs the udev rules of
the `udev` folder at the root of this repository.

## Host keyboard layout

Each base layer sends the keys for a keyboard layout of the host:

- Host sends each key as the key at the same position on a QWERTY keyboard, for
  any keyboard layout of the host
- BWPO is for a host that uses the `bwpo(ortho)` keyboard layout. It sends the
  keys of Host, and adds keys to Function, as the [Layers](#layers) section
  describes
- BWPO A is for a host that uses a standard AZERTY keyboard layout. It sends the
  keycodes that this keyboard layout turns into bwpo
- QWERTY sends the keys of a standard QWERTY keyboard, for a host that uses a
  QWERTY keyboard layout

The Host, BWPO, BWPO A and QWERTY keys of the Adjust layer switch to their base
layer until the Preonic restarts. The Save H, Save B, Save A and Save Q keys
below them also save their base layer in the EEPROM, and the Preonic starts on
the saved base layer. With an EEPROM that holds no saved base layer, it starts
on Host. A flash keeps the saved base layer. The EEPROM holds the number of this
layer, so after a change in the order of the layers, press a Save key again.

The `xkb` folder at the root of this repository contains the `bwpo(ortho)`
keyboard layout. On Linux with Wayland, install the content of that folder in
`~/.config/xkb` for your account, or in `/etc/xkb` for every account and the
login screen. X does not read these folders.

The Compose key sends Menu, which the `bwpo(ortho)` keyboard layout turns into
Compose. With another keyboard layout, the xkb option `compose:menu` does the
same.

The Lock and Select All keys send keys of the Consumer page of the USB HID
standard. The
[readme of the bwpo userspace](../../../../users/bwpo/readme.md#consumer-keys)
describes them, and how to bind Lock to locking the session.

## Layers

- On the QWERTY and BWPO A layers, Symbol keys replace the RAlt keys of the
  thumb row and activate a symbol layer. On the QWERTY layer, this symbol layer
  holds the US keys that the grid lacks. On the BWPO A layer, it holds the AltGr
  characters of bwpo
- Raise activates the NavNum layer, modeled on that of Ergo-L. It holds the
  navigation and editing keys under the left hand, and a numeric keypad under
  the right hand. The numeric keypad gives digits only when Num Lock is on
- Pressing a Raise key while NavNum is active switches to the Function layer,
  which holds the function keys. On the BWPO layer, Function also holds the
  accented letters and the editing shortcuts of `bwpo(ortho)`
- Holding the top right key of Function activates the Adjust layer, which holds
  the keys for the bootloader, the debug mode, the audio and the layers for the
  host keyboard layouts
- A third press on a Raise key ends Function, so that the presses on Raise go
  from the base layer to NavNum, then to Function, then back to the base layer

The editing keys of NavNum are keys of the USB HID standard, which do not depend
on the keyboard layout of the host. The editing shortcuts of the BWPO layer send
Ctrl with the keys of the `bwpo(ortho)` keyboard layout.

## One-shot keys

The Raise and Symbol keys are one-shot layer keys. The
[readme of the bwpo userspace](../../../../users/bwpo/readme.md#layer-keys)
describes how they work.

Shift, Ctrl, Alt and RAlt are one-shot modifiers. A tap applies the modifier to
the next key, and holding the key applies it until its release. The
[readme of the bwpo userspace](../../../../users/bwpo/readme.md#one-shot-modifiers)
describes how they work.

The keymap has no Caps Lock key. The Shift keys turn Caps Lock on and off by
sending the Caps Lock keycode, as the
[readme of the bwpo userspace](../../../../users/bwpo/readme.md#one-shot-modifiers)
describes. The host must not remap that keycode, as the xkb option
`compose:caps` does.

## Sounds

The keyboard plays a note when a NavNum, Function, Adjust or symbol layer is
activated, or when a one-shot modifier starts waiting, with a different note for
each layer and each modifier. When a layer ends or a modifier stops waiting, the
keyboard plays a low C. When a pending layer or a waiting modifier expires, it
plays the note of that layer or modifier, then the same note an octave lower.
The Audio key of the Adjust layer turns the audio on or off.
