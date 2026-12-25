// CMenuItem__Printf: formats a text into a static buffer.
#include "game/functions.h"
#include "newlib/stdarg.h"

extern "C" {
extern char gPrintfBuffers[][0x200];      // eight buffers, used in turn
extern U32 gPrintfCount;                // number of texts so far
char* __builtin_saveregs();             // with this type va_start copies in place, without a call of memcpy
}

// The result stays valid for the next seven calls. A text must be shorter than 0x200 characters.
extern "C" char* CMenuItem__Printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(gPrintfBuffers[gPrintfCount & 7], format, args);
    return gPrintfBuffers[gPrintfCount++ & 7];
}
