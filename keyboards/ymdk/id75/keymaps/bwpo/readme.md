# bwpo keymap for the ID75

A BÉPO-based layout for a 5×15 ortholinear grid, with direct access to the
digits and to the symbols of the BÉPO digit row on the home row. The three
middle columns hold the navigation keys.

The keymap is for the Idobao x YMDK ID75 with an RP2040, the `ymdk/id75/rp2040`
keyboard in QMK. The firmware leaves the underglow LEDs off.

`bwpo.kle.json` shows the keys of the BWPO layer and of its NavNum and Function
layers, with the characters that the `bwpo(ortho)` keyboard layout of the host
turns them into. To view it, paste its content in the Raw data tab of
[keyboard-layout-editor](https://www.keyboard-layout-editor.com).

## Flashing

`mise run flash:id75` shows the commit and the date of the latest GitHub release
of this repository, and asks for confirmation. It then downloads the firmware
from this release, waits until the ID75 is in bootloader mode, and flashes it.

With `--local`, `mise run flash:id75` flashes the locally compiled firmware,
`ymdk_id75_rp2040_bwpo.uf2` at the root of the repository, instead of the
release. The task shows the modification date of this file before it asks for
confirmation.

With `--yes` or `-y`, `mise run flash:id75` flashes without asking for
confirmation.

In bootloader mode, the RP2040 of the ID75 shows up as a USB drive named
`RPI-RP2`. The task waits until the desktop mounts this drive, then copies the
firmware to it. The keyboard restarts with the new firmware once the copy ends.
Without `--local`, the task also needs `gh` authenticated on GitHub. mise
installs `gh`, and the `nu` that runs the task, from the `[tools]` section of
`mise.toml`.

To put the ID75 in bootloader mode, tap Raise twice, then hold the top right key
and press the key at the position of B. Two quick presses on the reset button
under the PCB, or holding the top-left key while plugging the keyboard in, also
put it in bootloader mode.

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
layer until the ID75 restarts. The Save H, Save B, Save A and Save Q keys below
them also save their base layer in the EEPROM, and the ID75 starts on the saved
base layer. With an EEPROM that holds no saved base layer, it starts on Host. A
flash keeps the saved base layer. The EEPROM holds the number of this layer, so
after a change in the order of the layers, press a Save key again.

The `xkb` folder at the root of this repository contains the `bwpo(ortho)`
keyboard layout. On Linux with Wayland, install the content of that folder in
`~/.config/xkb` for your account, or in `/etc/xkb` for every account and the
login screen. X does not read these folders.

The Compose key sends Menu, which the `bwpo(ortho)` keyboard layout turns into
Compose. With another keyboard layout, the xkb option `compose:menu` does the
same.

The Lock and Select All keys send keys of the Consumer page of the USB HID
standard. The
[readme of the bwpo userspace](../../../../../users/bwpo/readme.md#consumer-keys)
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
  the keys for the bootloader and the layers for the host keyboard layouts
- A third press on a Raise key ends Function, so that the presses on Raise go
  from the base layer to NavNum, then to Function, then back to the base layer

The editing keys of NavNum are keys of the USB HID standard, which do not depend
on the keyboard layout of the host. The editing shortcuts of the BWPO layer send
Ctrl with the keys of the `bwpo(ortho)` keyboard layout.

## One-shot keys

The Raise and Symbol keys are one-shot layer keys. The
[readme of the bwpo userspace](../../../../../users/bwpo/readme.md#layer-keys)
describes how they work.

Shift and the RAlt keys are one-shot modifiers. A tap applies the modifier to
the next key only, and holding the key applies it until its release. If you tap
the key and press no other key, the modifier is released after the delay set by
`ONESHOT_TIMEOUT` in `config.h`. The
[readme of the bwpo userspace](../../../../../users/bwpo/readme.md#one-shot-modifiers)
describes how a tap on the key cancels the modifier while it is pending.

The Shift keys turn Caps Lock on and off by sending the Caps Lock keycode, as
the
[readme of the bwpo userspace](../../../../../users/bwpo/readme.md#one-shot-modifiers)
describes. The host must not remap that keycode, as the xkb option
`compose:caps` does.
