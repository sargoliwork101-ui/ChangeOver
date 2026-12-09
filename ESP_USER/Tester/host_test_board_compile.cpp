/*
 * [EN] Compile the sketch the way the Arduino IDE does, not the way the
 *      simulator does. The simulator sets ESP_USER_HEAP_EXTRA and links
 *      Simulator/stub_arduino.h, whose EspClass carries fake members the real
 *      board's EspClass has never had. On 2026-12-09 simple_http.h called
 *      ESP.getFsWriteCount() unguarded: every host test stayed green and the
 *      sketch stopped compiling on the machine with the board attached.
 *
 *      So this translation unit includes the same sketch with the extra
 *      switched off - that is the board's own code path - and it is compiled
 *      with -Wall -Wextra -Werror. Only compile it; there is nothing to run.
 */
#include "stub_arduino.h"
#include "stub_web_server.h"

#include "../ESP_USER.ino"

/* [EN] The board path must not reach the simulator's write counter at all. */
#ifdef ESP_USER_HEAP_EXTRA
#error "ESP_USER_HEAP_EXTRA must stay off: this build models the real board"
#endif

/* [EN] A file with no main() is fine for -fsyntax-only; this keeps it a TU. */
int main(void) { return 0; }
