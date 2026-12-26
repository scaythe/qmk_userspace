# bwpo keymap for the Preonic rev3

A BÉPO-based layout for a 5×12 ortholinear grid, with direct access to the
digits and to the symbols of the BÉPO digit row on the home row.

The [readme of the bwpo userspace](../../../../users/bwpo/readme.md) describes
the layers of the keymap, the keyboard layouts of the host that they support,
and the latch keys.

`bwpo.kle.json` shows the keys of the BWPO layer and of its NavNum and Function
layers, with the characters that the `bwpo(ortho)` keyboard layout of the host
turns them into. The legend on the front of a key is the modifier that the key
sends when held. To view this file, paste its content in the Raw data tab of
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

## Keys of the Preonic

On the Preonic, the Adjust layer also holds the keys for the debug mode and the
audio. The keymap has no Caps Lock key, so only the Shift keys turn Caps Lock on
and off.

## Sounds

The keyboard plays a note when a NavNum, Function, Adjust or symbol layer is
activated, or when a modifier is latched, with a different note for each layer
and each modifier. When a layer or a latched modifier ends, the keyboard plays a
low C. When the latches expire, it plays a C, then a low C. When layers are
locked, it plays a C, then a G. The Audio key of the Adjust layer turns the
audio on or off.
