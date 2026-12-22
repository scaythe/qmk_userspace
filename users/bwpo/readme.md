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

## Latch keys

The keys of the keymaps are of two kinds:

- Modifier keys change what the next keys do: the regular modifiers, such as
  GUI, the latch modifier keys and the layer keys
- Action keys are all the other keys

The latch layer keys and the latch modifier keys follow the same rules, which
delay no key. `tapping.c` tells a tap from a hold, and `latch_keys.c` keeps the
latch that a tap starts:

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

A keymap can define a `latched_layers_expired_keymap` function. The userspace
calls it when the latched layers end after `LATCH_TIMEOUT`.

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
Shift. The host reports the state of Caps Lock through the keyboard LEDs.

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
