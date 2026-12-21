#!/usr/bin/env bash
set -euo pipefail

test_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
build_dir="$(mktemp -d)"
trap 'rm -rf -- "$build_dir"' EXIT

# The host stubs supply the BSP declarations used by the platform source.
mkdir "$build_dir"/{metal,openamp}
touch "$build_dir"/metal/{atomic,assert,device,irq,utilities,log}.h \
      "$build_dir"/openamp/{rpmsg_virtio,remoteproc,rpmsg,virtio,open_amp}.h \
      "$build_dir"/{FreeRTOS,task,bspconfig,xparameters,xreg_cortexr5}.h

"${CC:-cc}" -std=c11 -Wall -Wextra -Werror -ffunction-sections -Wl,--gc-sections \
    -I"$build_dir" -I"$test_dir/../../machine/zynqmp_r5" \
    "$test_dir/test.c" -o "$build_dir/test"
"$build_dir/test"
printf 'ZynqMP RPMsg vdev lifecycle tests passed\n'
