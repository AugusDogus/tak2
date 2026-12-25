// Script natives that test and compare strings.
#define OWNS_801E16EC
#include "game/functions.h"
#include "game/script.h"

extern "C" {
int TopType(ts_Actor* ts, int thread) asm("ScriptTopType");

// Argument: a string or 0. Pushes 1 for 0 or an empty string.
void String__IsEmpty(ts_Actor* ts, int thread) {
    int owned;
    int empty = 0;
    char* text = ts_PopString(ts, thread, &owned);
    if (!text || !*text) empty = 1;
    if (owned && text) delete[] text;
    ts_PushInt(ts, thread, empty);
}

// Arguments: two strings, which may also be given as the address of a text. Pushes 0 when they are equal apart from case,
// otherwise the result of strcasecmp, or 1 when one is missing.
void String__CompareNoCase(ts_Actor* ts, int thread) {
    char* second = 0;
    int ownsSecond = 0;
    switch (TopType(ts, thread)) {
    case TS_INT:
        second = (char*)ts_PopInt(ts, thread);
        break;
    case TS_STRING:
    case TS_TEMP_STRING:
    case TS_HEAP_STRING:
        second = ts_PopString(ts, thread, &ownsSecond);
        break;
    }
    char* first = 0;
    int ownsFirst = 0;
    switch (TopType(ts, thread)) {
    case TS_INT:
        first = (char*)ts_PopInt(ts, thread);
        break;
    case TS_STRING:
    case TS_TEMP_STRING:
    case TS_HEAP_STRING:
        first = ts_PopString(ts, thread, &ownsFirst);
        break;
    }
    if (!first || !second) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, strcasecmp(first, second));
    if (ownsFirst && first) delete[] first;
    if (ownsSecond && second) delete[] second;
}
}
