# Tests of the bwpo userspace, for the test framework of QMK

KEY_OVERRIDE_ENABLE = yes
INTROSPECTION_KEYMAP_C = key_overrides.c

# The code of the userspace includes the keyboard, which the tests do not have
OPT_DEFS += -DQMK_KEYBOARD_H=\"quantum.h\"

VPATH += $(QMK_USERSPACE)/users/bwpo
include $(QMK_USERSPACE)/users/bwpo/rules.mk
