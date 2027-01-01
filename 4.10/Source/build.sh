#!/usr/bin/env bash
set -euo pipefail
src=$(cd "$(dirname "$0")" && pwd)
work=${1:-$(mktemp -d /root/paper410-XXXXXX)}
echo "$work" > "$src/../Validation/build-location.txt"
if [ ! -f "$work/Firmware/CMakeLists.txt" ]; then
    mkdir -p "$work"
    cd "$work"
    for package in PX4Firmware1.13.2.zip PX4Firmware1.13.2Update.zip; do
        unzip -oq "/mnt/e/Drone/PX4PSP/FirmwareZip/$package" || [ "$?" -eq 1 ]
    done
fi
cd "$work/Firmware"
test "$(git rev-parse HEAD)" = 4e76601df940cd4313c3dc35fc916194fa4547d9
mkdir -p "$work/external/src"
cp -r "$src/paper47" "$src/paper49" "$src/paper410" "$work/external/src/"
echo 'set(config_module_list_external paper47 paper49 paper410 PARENT_SCOPE)' > "$work/external/src/CMakeLists.txt"
export PATH="/root/gcc-arm-none-eabi-7-2017-q4-major/bin:$PATH"
cmake -S . -B build/bench49 -G Ninja -DCONFIG=px4_fmu-v6c_default -DPYTHON_EXECUTABLE=/usr/bin/python3 -DEXTERNAL_MODULES_LOCATION="$work/external" > "$src/../Validation/cmake.log" 2>&1
ninja -C build/bench49 -j8 > "$src/../Validation/ninja.log" 2>&1
cp build/bench49/px4_fmu-v6c_default.px4 "$src/../Firmware/px4_6c_paper410.px4"
tail -n 14 "$src/../Validation/ninja.log"
