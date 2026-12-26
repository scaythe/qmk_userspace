# bwpo keymap for the ID75

A BÉPO-based layout for a 5×15 ortholinear grid, with direct access to the
digits and to the symbols of the BÉPO digit row on the home row. The three
middle columns hold the navigation keys.

The keymap is for the Idobao x YMDK ID75 with an RP2040, the `ymdk/id75/rp2040`
keyboard in QMK. The firmware leaves the underglow LEDs off.

The [readme of the bwpo userspace](../../../../../users/bwpo/readme.md)
describes the layers of the keymap, the keyboard layouts of the host that they
support, and the latch keys.

`bwpo.kle.json` shows the keys of the BWPO layer and of its NavNum and Function
layers, with the characters that the `bwpo(ortho)` keyboard layout of the host
turns them into. The legend on the front of a key is the modifier that the key
sends when held. To view this file, paste its content in the Raw data tab of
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

To put the ID75 in bootloader mode, tap the Function key, then hold the top
right key and press the key at the position of B. Two quick presses on the reset
button under the PCB, or holding the top-left key while plugging the keyboard
in, also put it in bootloader mode.
