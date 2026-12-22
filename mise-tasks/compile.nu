#!/usr/bin/env nu
#MISE description="Compile the firmware of the build targets of qmk.json in the QMK CLI container"

use lib/qmk-firmware.nu [prepare-qmk-firmware run-with-qmk-firmware]

def main [] {
  let qmk_firmware = prepare-qmk-firmware
  remove-failure-logs $qmk_firmware
  run-with-qmk-firmware $qmk_firmware [--workdir /qmk_userspace] [qmk userspace-compile]
}

# QMK reports the failures of the logs in the build folder whose names hold its
# process id. In the container, this id is always the same, so the failure logs
# of an earlier compilation would make this one fail.
def remove-failure-logs [qmk_firmware: string] {
  glob ($qmk_firmware | path join ".build" "failed.log.*") | each {|log| rm $log } | ignore
}
