# bwpo userspace

Code shared by the bwpo keymaps. QMK builds it with every keymap named `bwpo`.

`bwpo.c` defines `process_record_user`. A keymap processes its own keycodes in a
`process_record_keymap` function, with the same signature and return value.

`bwpo_keycodes.h` defines the keycodes of the userspace that the keymaps use.

## Latch keys

The latch layer keys and the latch modifier keys follow the same rules, which
delay no key. `latch_keys.c` tells a tap from a hold, and keeps the latch that a
tap starts:

- A latch key applies its layer or its modifier from its press to its release,
  like a regular key
- A press of the key during which another key is pressed, or that lasts longer
  than `TAPPING_TERM`, is a hold. A shorter press during which no other key is
  pressed is a tap
- A tap also latches the layer or the modifier of the key, as the latch actions
  of xkb do on the host: the layer or the modifier then applies to the next key
  only
- A second press on a key ends the latch of its layer or its modifier, and
  cannot start a new latch
- If the `config.h` of the keymap sets `LATCH_TIMEOUT` to a positive value, a
  latch ends after this delay when no other key is pressed. Otherwise, it lasts
  until the next key ends it

## Layer keys

`layer_keys.c` handles the layer keys of the keymaps in place of QMK: the latch
layer keys, which `LA_LAYER` in `bwpo_keycodes.h` gives for each layer, and the
MO keys, whose tap latches nothing:

- When several layer keys are held or latched, their layers apply together, and
  the one that comes last in the keymap takes precedence, as in QMK
- If the `config.h` of the keymap defines `LAST_LAYER_KEY_WINS`, only the layer
  of the last pressed layer key applies, even when the layer of an older one
  comes after it in the keymap. When the last one is released, the layer of the
  previous one applies again
- A layer key pressed while a layer is latched ends that layer, then has its
  usual effect
- A modifier key, regular or latch, leaves a latched layer latched
- A tap on a latch layer key does nothing when a held key already applies its
  layer

A keymap can define a `latched_layer_expired_keymap` function. The userspace
calls it with a latched layer that ends after `LATCH_TIMEOUT`.

## Latch modifiers

`latch_mods.c` handles the latch modifier keys of the keymaps, the `LA_*` keys
of `bwpo_keycodes.h`, in place of the OSM keys of QMK. The host receives each
press of the key as a press of its modifier, taps included. The keyboard sends a
latched modifier again with the next key that is neither a modifier nor a layer
key, and ends the latch after that key. A click of the mouse does not get a
latched modifier.

A keymap can define a `latched_mods_changed_keymap` function, which the
userspace calls with the latched modifiers each time they change, and a
`latched_mods_expired_keymap` function, which it calls with the modifiers that
end after `LATCH_TIMEOUT`.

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
