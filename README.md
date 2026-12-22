# bwpo QMK userspace

This repository holds the bwpo keymaps of the Preonic rev3 and of the Idobao x
YMDK ID75 with an RP2040. It is a
[QMK userspace](https://docs.qmk.fm/newbs_external_userspace), which QMK
compiles together with a separate clone of
[qmk_firmware](https://github.com/qmk/qmk_firmware), without a fork of it.

## Contents

- [`keyboards/preonic/keymaps/bwpo`](keyboards/preonic/keymaps/bwpo/readme.md)
  holds the keymap of the Preonic rev3
- [`keyboards/ymdk/id75/keymaps/bwpo`](keyboards/ymdk/id75/keymaps/bwpo/readme.md)
  holds the keymap of the ID75
- [`users/bwpo`](users/bwpo/readme.md) holds the code shared by the keymaps
  named `bwpo`, and its readme describes their layers
- `tests/bwpo` holds the tests of this shared code, for the test framework of
  QMK
- `xkb` holds the `bwpo(ortho)` keyboard layout for Linux hosts. The
  [readme of the bwpo userspace](users/bwpo/readme.md#host-keyboard-layout) says
  where to install it
- `xorg` holds the X configuration of the bwpo keyboards. The comments of
  `50-bwpo-keyboards.conf` say where to install it
- `udev` holds the udev rules that give access to the bootloader of the Preonic.
  The comments of `50-bwpo-keyboards.rules` say where to install it
- `qmk.json` lists the build targets, each made of a keyboard and a keymap

## Build with GitHub

`.github/workflows/build_binaries.yaml` compiles the build targets of `qmk.json`
on each push that changes the firmware, and publishes the firmware in the
`latest` release of this repository. Its `paths-ignore` list names the files
that do not change the firmware. The `qmk_repo` and `qmk_ref` parameters of its
`build` job set the QMK repository and branch that it compiles with.

## Build locally

`mise run compile` compiles the firmware in a container, without installing QMK
on the host. The [Tasks](#tasks) section describes it.

## Tasks

`mise.toml` and the `mise-tasks` folder define tasks that mise runs with the
tools of the `[tools]` section of `mise.toml`. The tasks that use the
`ghcr.io/qmk/qmk_cli` container image run it with podman, or with docker when
podman is missing:

- `mise run compile` compiles the firmware of the build targets of `qmk.json` in
  the `ghcr.io/qmk/qmk_cli` container image, and copies it to the root of the
  repository. It uses the `qmk_firmware` clone next to this repository, and
  clones it with its submodules if it is missing. It shows the commit of this
  clone, and does not update it. Before compiling, it removes the failure logs
  of earlier compilations from the build folder of the clone
- `mise run flash:id75` flashes the ID75 with the firmware of the latest GitHub
  release. With `--local`, it flashes the firmware compiled locally. The
  [readme of the ID75 keymap](keyboards/ymdk/id75/keymaps/bwpo/readme.md#flashing)
  describes this task
- `mise run flash:preonic` flashes the Preonic with the firmware of the latest
  GitHub release. With `--local`, it flashes the firmware compiled locally. The
  [readme of the Preonic keymap](keyboards/preonic/keymaps/bwpo/readme.md#flashing)
  describes this task
- `mise run test` runs the tests of `tests/bwpo` in the same container image,
  with the same `qmk_firmware` clone as `mise run compile`
- `mise run lint` checks the syntax of the Nushell scripts of the tasks and of
  their modules

## Formatting

`dprint fmt` formats the C and C++ files with clang-format, according to
`.clang-format`, and the JSON, Markdown, TOML and YAML files with its own
plugins. mise installs dprint and clang-format from the `[tools]` section of
`mise.toml`. In the keymaps, `// clang-format off` and `// clang-format on`
surround the keymap arrays, whose columns are aligned by hand.
