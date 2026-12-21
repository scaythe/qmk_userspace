# bwpo userspace

Code shared by the bwpo keymaps. QMK builds it with every keymap named `bwpo`.

`bwpo.c` defines `process_record_user`. A keymap processes its own keycodes in a
`process_record_keymap` function, with the same signature and return value.

`bwpo_keycodes.h` defines the keycodes of the userspace that the keymaps use.

## Layer keys

`layer_keys.c` handles the layer keys of the keymaps in place of QMK: the latch
layer keys, which `LA_LAYER` in `bwpo_keycodes.h` gives for each layer, and the
MO keys. It tells a tap from a hold without delaying any key:

- A layer key applies its layer as soon as it is pressed
- A press of a layer key during which another key is pressed, or that lasts
  longer than `TAPPING_TERM`, is a hold, and the layer applies until the release
  of the key. A shorter press during which no other key is pressed is a tap
- A tap on a latch layer key latches its layer, as the latch actions of xkb do
  on the host: the layer applies to the next key only. If no other key is
  pressed, the layer ends after the delay set by `LATCH_TIMEOUT` in the
  `config.h` of the keymap. If the `config.h` of the keymap does not set
  `LATCH_TIMEOUT` to a positive value, the layer stays latched until the next
  key press
- When several layer keys are held or latched, their layers apply together, and
  the one that comes last in the keymap takes precedence, as in QMK
- If the `config.h` of the keymap defines `LAST_LAYER_KEY_WINS`, only the layer
  of the last pressed layer key applies, even when the layer of an older one
  comes after it in the keymap. When the last one is released, the layer of the
  previous one applies again
- A layer key pressed while a layer is latched ends that layer, then has its
  usual effect
- A modifier key, regular or latch, leaves a latched layer latched
- A tap on a key of the latched layer cancels that layer. Holding that key
  applies the layer until its release
- A tap on a latch layer key does nothing when a held key already applies its
  layer

A keymap can define a `latched_layer_expired_keymap` function. The userspace
calls it with a latched layer that ends after `LATCH_TIMEOUT`.

## Latch modifiers

`latch_mods.c` handles the latch modifier keys of the keymaps, the `LA_*` keys
of `bwpo_keycodes.h`, in place of the OSM keys of QMK. A latch modifier key
sends its modifier to the host from its press to its release, like a regular
modifier key. A tap on the key also latches its modifier in the keyboard:

- A tap is a press shorter than `TAPPING_TERM` during which no other key is
  pressed
- The keyboard sends a latched modifier again with the next key that is neither
  a modifier nor a layer key, and ends it after that key. A click of the mouse
  does not get a latched modifier
- A tap on the key while its modifier is latched ends the latch
- If the `config.h` of the keymap sets `LATCH_TIMEOUT` to a positive value, a
  latched modifier ends after this delay

A keymap can define a `latched_mods_changed_keymap` function, which the
userspace calls with the latched modifiers each time they change, and a
`latched_mods_expired_keymap` function, which it calls with the modifiers that
end after `LATCH_TIMEOUT`.

A tap on a Shift key while the other Shift key is held turns Caps Lock on or
off, and a tap on a Shift key while Caps Lock is on turns it off. Such a tap
sends Caps Lock instead of latching Shift, and ends a latched Shift of the other
side. The host reports the state of Caps Lock through the keyboard LEDs.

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
