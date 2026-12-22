use container.nu [run-qmk-container]

const qmk_firmware_url = "https://github.com/qmk/qmk_firmware.git"

# Clones qmk_firmware next to this repository if it is missing, shows the commit
# of the clone, then returns its path
export def prepare-qmk-firmware [] {
  let path = $env.PWD | path dirname | path join "qmk_firmware"
  if not ($path | path exists) { clone-qmk-firmware $path }
  print-qmk-firmware-commit $path
  $path
}

# Runs a command in the QMK CLI container image, with the qmk_firmware clone in
# /qmk_firmware and this repository in /qmk_userspace. The :z option relabels the
# mounted folders so that SELinux lets the container read and write them.
# QMK_HOME and QMK_USERSPACE locate the folders without a QMK configuration file,
# which the container could not write as a user other than root.
export def run-with-qmk-firmware [qmk_firmware: string, options: list<string>, command: list<any>] {
  let mounts = [
    --volume $"($qmk_firmware):/qmk_firmware:z"
    --volume $"($env.PWD):/qmk_userspace:z"
    --env QMK_HOME=/qmk_firmware
    --env QMK_USERSPACE=/qmk_userspace
  ]
  run-qmk-container ($mounts ++ $options) $command
}

def clone-qmk-firmware [path: string] {
  ^git clone --recurse-submodules $qmk_firmware_url $path
}

def print-qmk-firmware-commit [path: string] {
  let commit = ^git -C $path log -1 --format="%h %cs %s"
  print $"qmk_firmware: ($commit)"
}
