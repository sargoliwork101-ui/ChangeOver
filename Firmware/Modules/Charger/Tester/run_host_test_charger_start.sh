#!/usr/bin/env bash
# [EN] Host unit test for the charger START conditions: compiles the
#      PRODUCTION charger.c together with a stub world (fake tick clock,
#      fake BSP PWM/GPIO, fake Fault permission and boot gate, fake
#      Imbalance verdict) and measures when the stage really leaves zero
#      duty. No board, no RTOS, no HAL.
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$(cd ../../../.. && pwd)"
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O0 \
    -I "${ROOT}/Firmware/App/Inc" \
    -I "${ROOT}/Firmware/Bsp/Inc" \
    -I "${ROOT}/Firmware/Config/Inc" \
    -I "${ROOT}/Firmware/Rtos/Inc" \
    -I "${ROOT}/Firmware/Modules/CalLut" \
    -I "${ROOT}/Firmware/Modules/Charger" \
    -I "${ROOT}/Firmware/Modules/Changeover" \
    -I "${ROOT}/Firmware/Modules/Diag" \
    -I "${ROOT}/Firmware/Modules/EspLink" \
    -I "${ROOT}/Firmware/Modules/Fault" \
    -I "${ROOT}/Firmware/Modules/FlashLock" \
    -I "${ROOT}/Firmware/Modules/Imbalance" \
    -I "${ROOT}/Firmware/Modules/Jitter" \
    -I "${ROOT}/Firmware/Modules/Measurement" \
    -I "${ROOT}/Firmware/Modules/McuPowerPath" \
    -I "${ROOT}/Firmware/Modules/Protection" \
    -I "${ROOT}/Firmware/Modules/Rtos" \
    -I "${ROOT}/Firmware/Modules/Ui" \
    -I "${ROOT}/CubeIDE/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2" \
    -I "${ROOT}/CubeIDE/Middlewares/Third_Party/FreeRTOS/Source/include" \
    -I "${ROOT}/CubeIDE/Drivers/CMSIS/Include" \
    host_test_charger_start.c "${ROOT}/Firmware/Modules/Charger/charger.c" \
    -o host_test_charger_start
./host_test_charger_start
echo "CHARGER START HOST TEST: PASS"
