# bwpo userspace

Code shared by the bwpo keymaps. QMK builds it with every keymap named `bwpo`.

`bwpo.c` defines `process_record_user`. A keymap processes its own keycodes in a
`process_record_keymap` function, with the same signature and return value.

## Layer keys

`layer_keys.c` handles the OSL and MO keys of the keymaps in place of QMK:

- A press of a layer key that lasts longer than the tapping term of QMK,
  `TAPPING_TERM`, is a hold, even when no other key is pressed. A shorter press
  is a tap
- A held layer key applies its layer until its release
- A tap on an OSL key leaves its layer pending: the layer applies to the next
  key only. If no other key is pressed, the layer ends after the delay set by
  `ONESHOT_TIMEOUT` in the `config.h` of the keymap. If the `config.h` of the
  keymap does not set `ONESHOT_TIMEOUT` to a positive value, the layer stays
  pending until the next key press
- When several layer keys are held or pending, their layers apply together, and
  the one that comes last in the keymap takes precedence, as in QMK
- If the `config.h` of the keymap defines `LAST_LAYER_KEY_WINS`, only the layer
  of the last pressed layer key applies, even when the layer of an older one
  comes after it in the keymap. When the last one is released, the layer of the
  previous one applies again
- A layer key pressed while a layer is pending ends that layer, then has its
  usual effect
- A modifier key, regular or one-shot, leaves a pending layer pending
- A tap on a key of the pending layer cancels that layer. Holding that key
  applies the layer until its release
- A tap on an OSL key does nothing when a held key already applies its layer

## One-shot modifiers

`oneshot_mods.c` cancels a pending one-shot modifier when its OSM key, or the
OSM key of the same modifier on the other side, is tapped. QMK adds the modifier
again on a slow tap, and ignores a quick one.

Tapping both Shift keys turns Caps Lock on, and tapping one of them turns it
off. When the Shift of the other side is held or pending, or when Caps Lock is
on, a tap on a one-shot Shift sends Caps Lock instead, and cancels a pending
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
