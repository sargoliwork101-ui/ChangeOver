#!/usr/bin/env bash
# [EN] Host test for the UI empty-pack announcement: compiles the PRODUCTION
#      ui_led.c, ui_buzzer.c and rtos_time.c together with a stub world (fake
#      kernel clock, GPIO recorder, module faces) and measures how long the
#      buzzer pin stays high. No board, no RTOS, no HAL.
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$(cd ../../../.. && pwd)"
CC="${CC:-gcc}"
"$CC" -std=c11 -Wall -Wextra -Wpedantic -Werror -O0 \
    -Wno-unused-function \
    -I "${ROOT}/Firmware/App/Inc" \
    -I "${ROOT}/Firmware/Bsp/Inc" \
    -I "${ROOT}/Firmware/Config/Inc" \
    -I "${ROOT}/Firmware/Rtos/Inc" \
    -I "${ROOT}/Firmware/Modules/Ui" \
    -I "${ROOT}/Firmware/Modules/Fault" \
    -I "${ROOT}/Firmware/Modules/Charger" \
    -I "${ROOT}/Firmware/Modules/Imbalance" \
    -I "${ROOT}/Firmware/Modules/Changeover" \
    -I "${ROOT}/Firmware/Modules/Measurement" \
    -I "${ROOT}/CubeIDE/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2" \
    -I "${ROOT}/CubeIDE/Middlewares/Third_Party/FreeRTOS/Source/include" \
    -I "${ROOT}/CubeIDE/Drivers/CMSIS/Include" \
    host_test_ui_beep.c \
    "${ROOT}/Firmware/Modules/Ui/ui_led.c" \
    "${ROOT}/Firmware/Modules/Ui/ui_buzzer.c" \
    "${ROOT}/Firmware/Rtos/Src/rtos_time.c" \
    -o host_test_ui_beep
./host_test_ui_beep
echo "UI BEEP HOST TEST: PASS"
