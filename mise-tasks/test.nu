#!/usr/bin/env nu
#MISE description="Run the tests of the bwpo userspace in the QMK CLI container"

use lib/qmk-firmware.nu [prepare-qmk-firmware run-with-qmk-firmware]

# QMK looks for the tests in its own tests folder only, so the container mounts
# those of this repository there
def main [] {
  let qmk_firmware = prepare-qmk-firmware
  let options = [
    --volume $"($env.PWD | path join tests bwpo):/qmk_firmware/tests/bwpo:z"
    --workdir /qmk_firmware
  ]
  run-with-qmk-firmware $qmk_firmware $options [make SKIP_GIT=yes test:bwpo]
}
