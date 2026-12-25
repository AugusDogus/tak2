// The number of the script that a thread of an actor runs.
#define OWNS_802ABEEC
#include "game/functions.h"
#include "game/script.h"

extern "C" {

// Entry in the high byte, sub-action in the low byte; 0xFFFF without a thread.
int ts_GetCurrentScript(ts_Actor* ts, int thread) {
    ts_Thread* t = ts->threads[thread];
    if (t) return t->label;
    return 0xFFFF;
}

void ts_SetCurrentScript(ts_Actor* ts, int thread, int script) { ts->threads[thread]->label = script; }

}
