// Adapted from doldecomp/dolsdk2004 (no licence stated)
#include <dolphin/dsp.h>

#include "__dsp.h"

void __DSP_debug_printf(const char* fmt, ...) {}

DSPTaskInfo* __DSPGetCurrentTask(void) {
    return __DSP_curr_task;
}
