# bwpo userspace

Code shared by the bwpo keymaps. QMK builds it with every keymap named `bwpo`.

`bwpo.c` defines `process_record_user`. A keymap processes its own keycodes in a
`process_record_keymap` function, with the same signature and return value.

A keymap changes the state of its layers in a `layer_state_set_keymap` function,
which the userspace calls with the state that it has computed, and which returns
the new state.

`bwpo_keycodes.h` defines the keycodes of the userspace that the keymaps use.
`bwpo_layers.h` defines the layers of the keymaps, and the keys that activate
them. Each keymap defines the keys of these layers in its own `keymap.c`.

`key_overrides.c` defines the QMK key overrides of the BWPO A layer, the base
layer for a host that uses an AZERTY keyboard layout. With Shift, the
punctuation keys of this layer send the shifted characters of the bwpo layout.

## Host keyboard layout

Each base layer sends the keys for a keyboard layout of the host:

- Host sends each key as the key at the same position on a QWERTY keyboard, for
  any keyboard layout of the host. The exception is the `/`, `-`, `,` and `.`
  keys of its NavNum layer, which suit only a host that uses Ergo-L
- BWPO is for a host that uses the `bwpo(ortho)` keyboard layout. It sends the
  keys of Host, except for the `/`, `-`, `,` and `.` keys of NavNum, and adds
  keys to Function, as the [Layers](#layers) section describes
- BWPO A is for a host that uses a standard AZERTY keyboard layout. It sends the
  keycodes that this keyboard layout turns into bwpo
- QWERTY sends the keys of a standard QWERTY keyboard, for a host that uses a
  QWERTY keyboard layout

The Host, BWPO, BWPO A and QWERTY keys of the Adjust layer switch to their base
layer until the keyboard restarts. The Save H, Save B, Save A and Save Q keys
below them also save their base layer in the EEPROM, and the keyboard starts on
the saved base layer. With an EEPROM that holds no saved base layer, it starts
on Host. A flash keeps the saved base layer. The EEPROM identifies this layer by
its position among the layers, so after a change in the order of the layers,
press a Save key again.

The `xkb` folder at the root of this repository contains the `bwpo(ortho)`
keyboard layout. On Linux with Wayland, install the content of that folder in
`~/.config/xkb` for your account, or in `/etc/xkb` for every account and the
login screen. X does not read these folders.

The Compose key sends Menu, which the `bwpo(ortho)` keyboard layout turns into
Compose. With another keyboard layout, the xkb option `compose:menu` does the
same.

The Lock and Select All keys send keys of the Consumer page of the USB HID
standard. The [Consumer keys](#consumer-keys) section describes them, and how to
bind Lock to locking the session.

## Layers

- On the QWERTY and BWPO A layers, Symbol keys replace the RAlt keys of the
  thumb row and activate a symbol layer. On the QWERTY layer, this symbol layer
  holds the US keys that the grid lacks. On the BWPO A layer, it holds the AltGr
  characters of bwpo
- The NavNum key activates the NavNum layer, modeled on that of Ergo-L. It holds
  the navigation and editing keys under the left hand, and the digits under the
  right hand. The correct keycodes for the `/`, `-`, `,` and `.` keys next to
  the digits depend on the keyboard layout of the host, so each base layer has
  its own version of these four keys. The BWPO A layer also has its own digit
  keys, because AZERTY types digits with Shift. The Nav Lock key keeps NavNum on
  without a held key, as the [Layer keys](#layer-keys) section describes
- The Function key activates the Function layer, which holds F1 to F13 and keys
  such as Print Screen. On the BWPO base layer, the Function layer also holds
  the accented letters and the editing shortcuts of `bwpo(ortho)`
- Holding the top right key of the Function layer activates the Adjust layer,
  which holds the keys for the bootloader, the layers for the host keyboard
  layouts, and the HRM key, which turns the [home row mods](#home-row-mods) of
  the letters off and on

The editing keys of NavNum are keys of the USB HID standard, which do not depend
on the keyboard layout of the host. The editing shortcuts of the BWPO layer send
Ctrl with the keys of the `bwpo(ortho)` keyboard layout.

## Latch keys

The keys of the keymaps are of two kinds:

- Modifier keys change what the next keys do: the regular modifiers, such as
  GUI, the latch modifier keys, the layer keys, the Nav Lock key and the held
  home row mods
- Action keys are all the other keys, including the tapped home row mods

The NavNum, Function and Symbol keys are latch layer keys, and Shift, Ctrl, Alt
and RAlt are latch modifier keys. They follow the same rules, which delay no
key, unlike those of the [home row mods](#home-row-mods). `tapping.c` tells a
tap from a hold, and `latch_keys.c` keeps the latch that a tap starts:

- A latch key applies its layer or its modifier from its press to its release,
  like a regular key
- A press of the key is a tap when it is shorter than `TAPPING_TERM` and no
  action key is pressed during it
- A tap also latches the layer or the modifier of the key, as the latch actions
  of xkb do on the host: the layer or the modifier then applies to the next
  action key only, and ends after it
- Several latch keys tapped together, or held one after the other and released
  before `TAPPING_TERM`, all latch their layer or their modifier
- A second press on a key ends the latch of its layer or its modifier, and
  cannot start a new latch
- The latches end together when no action key is pressed during `LATCH_TIMEOUT`
  after the last latch. The `config.h` of the userspace sets this delay, and the
  `config.h` of a keymap can redefine it. With 0, the latches last until the
  next action key ends them

## Layer keys

`layer_keys.c` handles the layer keys of the keymaps in place of QMK: the latch
layer keys, which `LA_LAYER` in `bwpo_keycodes.h` gives for each layer, and the
MO keys, whose tap latches nothing:

- When several layer keys are held or latched, their layers apply together, and
  the one that comes last in the keymap takes precedence, as in QMK
- A layer key pressed while layers are latched ends these layers, then has its
  usual effect
- A tap on a latch layer key does nothing when a held key already applies its
  layer
- `LAYER_LOCK`, the Nav Lock key of the NavNum layer, locks the held and latched
  layers, which then stay on after the release of their keys, for any number of
  action keys and without a time limit. A press on `LAYER_LOCK` or on any layer
  key ends the lock. Tapping the key of a locked layer unlocks this layer
  without latching it

A keymap can define a `latched_layers_expired_keymap` function. The userspace
calls it when the latched layers end after `LATCH_TIMEOUT`. A keymap can also
define a `layers_locked_keymap` function, which the userspace calls when
`LAYER_LOCK` locks layers.

## Latch modifiers

`latch_mods.c` handles the latch modifier keys of the keymaps, the `LA_*` keys
of `bwpo_keycodes.h`, in place of the OSM keys of QMK. The host receives each
press of the key as a press of its modifier, taps included. The keyboard sends a
latched modifier again with the next action key, and ends the latch after that
key. A click of the mouse does not get a latched modifier.

When several keys have the same modifier, such as the two RAlt keys, the
modifier applies until the last of the held ones is released. A tap on one of
them latches nothing while another one is held.

A keymap can define a `latched_mods_changed_keymap` function, which the
userspace calls with the latched modifiers each time they change, and a
`latched_mods_expired_keymap` function, which it calls when the latched
modifiers end after `LATCH_TIMEOUT`.

## Caps Lock

`caps_lock.c` turns Caps Lock on and off with the latch Shift keys, as the xkb
option `shift:both_capslock_cancel` does on the host. A Shift key pressed while
the other Shift key is held turns Caps Lock on or off, and a Shift key pressed
while Caps Lock is on turns it off. Such a press sends Caps Lock, and latches no
Shift. The host reports the state of Caps Lock through the keyboard LEDs. Do not
remap the Caps Lock keycode on the host, for example with the xkb option
`compose:caps`, because the Shift keys would then no longer toggle Caps Lock.

`rules.mk` disables Command, a QMK feature that turns the other keys into
commands while both Shift keys are held.

## Home row mods

The home row mods are keys of the home row that send their character when
tapped, and act as a modifier when held. From the little finger to the index
finger, their modifiers are Shift, GUI, Ctrl and Alt. The keymaps have home row
mods in these places:

- On the letters, for both hands, except with the BWPO A layer. The HRM key of
  the Adjust layer turns them off and on, and they are on when the keyboard
  starts
- On the right hand of the NavNum layer, except with the BWPO A layer
- On the right hand of the Function layer. On the BWPO base layer, the keys also
  send the accented letters. On the other base layers, they are regular
  modifiers

Except where they are regular modifiers, the home row mods are QMK mod-tap keys,
and their modifiers do not latch:

- A key held for less than `HOME_ROW_MOD_TAPPING_TERM` sends its character on
  its release. A key held for longer is a modifier, whatever the keys pressed in
  the meantime
- Until QMK has told a tap from a hold, it holds back the other keys pressed,
  then sends them to the host in the right order
- A home row mod on a letter, pressed less than `FLOW_TAP_TERM` after a key that
  types text, such as another letter or Space, sends its letter on its press and
  cannot act as a modifier

The `config.h` of the userspace sets these two delays.

## Consumer keys

`consumer_keys.c` handles the keys of the keymaps that send a usage of the
Consumer page of the USB HID standard, for which QMK has no keycode. These
usages do not depend on the keyboard layout of the host:

- `LOCK_SCREEN` sends AL Terminal Lock/Screensaver, the screen lock key, which
  Linux names `KEY_SCREENLOCK` and xkb `XF86ScreenSaver`
- `SELECT_ALL` sends AC Select All. On a Linux host, it selects nothing at the
  moment

The desktop must bind the screen lock key to locking the session. GNOME reads
`XF86ScreenSaver` in a shortcut as `XF86Screensaver`, another key, because it
ignores case in key names. In GNOME, bind the key by its xkb keycode, `0xa0`:

```sh
gsettings set org.gnome.settings-daemon.plugins.media-keys screensaver "['<Super>l', '0xa0']"
```
