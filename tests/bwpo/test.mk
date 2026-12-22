# Tests of the bwpo userspace, for the test framework of QMK

# The code of the userspace includes the keyboard, which the tests do not have
OPT_DEFS += -DQMK_KEYBOARD_H=\"quantum.h\"

# QMK does not include the config.h of the userspace in the tests
OPT_DEFS += -include $(QMK_USERSPACE)/users/bwpo/config.h

VPATH += $(QMK_USERSPACE)/users/bwpo
include $(QMK_USERSPACE)/users/bwpo/rules.mk
