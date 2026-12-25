// CMenuItem__Printf: formats a text into a static buffer.
#include "game/functions.h"
#include "newlib/stdarg.h"

extern "C" {
char* __builtin_saveregs();             // with this type va_start copies in place, without a call of memcpy
}

U32 gPrintfCount = 0;                   // number of texts so far
// No code uses these three; their owner is a guess, the next unit is world_effects.
static S32 sUnusedAfterPrintfCount = 0;
static S32 sUnusedMenuWord;
static S32 sUnusedMenuWords[3];

// The result stays valid for the next seven calls. A text must be shorter than 0x200 characters.
extern "C" char* CMenuItem__Printf(const char* format, ...)
{
    static char buffers[9][0x200];      // the first eight are used in turn, the last one never
    va_list args;
    va_start(args, format);
    vsprintf(buffers[gPrintfCount & 7], format, args);
    return buffers[gPrintfCount++ & 7];
}
