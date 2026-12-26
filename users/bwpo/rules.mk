KEY_OVERRIDE_ENABLE = yes
INTROSPECTION_KEYMAP_C = key_overrides.c

# While both Shift keys are held, Command turns the other keys into commands,
# such as starting the bootloader or clearing the EEPROM. caps_lock.c uses the
# same two keys.
COMMAND_ENABLE = no

SRC += bwpo.c caps_lock.c consumer_keys.c home_row_mods.c latch_keys.c layer_keys.c latch_mods.c tapping.c
