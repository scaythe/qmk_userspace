# bwpo userspace

Code shared by the bwpo keymaps. QMK builds it with every keymap named `bwpo`.

`bwpo.c` defines `process_record_user`. A keymap processes its own keycodes in a
`process_record_keymap` function, with the same signature and return value.

`bwpo_keycodes.h` defines the keycodes of the userspace that the keymaps use.

## Layer keys

`layer_keys.c` handles the layer keys of the keymaps in place of QMK: the
one-shot layer keys, which `OSH_LAYER` in `bwpo_keycodes.h` gives for each
layer, and the MO keys. It tells a tap from a hold by the order of the keys,
without a timer:

- A layer key applies its layer as soon as it is pressed
- A press of a layer key during which another key is pressed is a hold, and the
  layer applies until the release of the key. A press during which no other key
  is pressed is a tap, however long it lasts
- A tap on a one-shot layer key leaves its layer pending: the layer applies to
  the next key only. If no other key is pressed, the layer ends after the delay
  set by `ONESHOT_TIMEOUT` in the `config.h` of the keymap. If the `config.h` of
  the keymap does not set `ONESHOT_TIMEOUT` to a positive value, the layer stays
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
- A tap on a one-shot layer key does nothing when a held key already applies its
  layer

A keymap can define a `pending_layer_expired_keymap` function. The userspace
calls it with a pending layer that ends after `ONESHOT_TIMEOUT`.

## One-shot modifiers

`oneshot_mods.c` handles the one-shot modifier keys of the keymaps, the `OSH_*`
keys of `bwpo_keycodes.h`, in place of the OSM keys of QMK. Like the layer keys,
it tells a tap from a hold by the order of the keys, without a timer:

- A one-shot modifier key sends its modifier as soon as it is pressed
- If another key is pressed while the key is held, the modifier is released with
  the key
- Otherwise, the modifier stays held after the release of the key, and waits for
  the next key that is neither a modifier nor a layer key. It is released once
  QMK has sent the press of that key. The host sees the modifier held while it
  waits, so a mouse click gets it too
- A press on the key while its modifier waits keeps the modifier held. If no
  other key is pressed during this press, the release of the key releases the
  modifier
- If the `config.h` of the keymap sets `ONESHOT_TIMEOUT` to a positive value, a
  waiting modifier is released after this delay

This code takes the idea of the
[one-shot modifiers of Callum Oakley](https://github.com/callum-oakley/qmk_firmware/tree/master/users/callum),
which also send the modifier on the press of the key and wait without a timer.

A keymap can define a `oneshot_mods_changed_keymap` function, which the
userspace calls with the waiting modifiers each time they change, and a
`oneshot_mods_expired_keymap` function, which it calls with the modifiers that
it releases after `ONESHOT_TIMEOUT`.

Tapping both Shift keys turns Caps Lock on, and tapping one of them turns it
off. When the Shift of the other side is held or waiting, or when Caps Lock is
on, a tap on a one-shot Shift sends Caps Lock instead, and releases a waiting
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
