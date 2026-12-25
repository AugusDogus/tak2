// CMenuItem__Printf: formats a text into a static buffer.
#define OWNS_802D4B74
#include "game/functions.h"
#include "newlib/stdarg.h"

extern "C" {
extern char lbl_803DB048[][0x200];      // eight buffers, used in turn
extern U32 lbl_8040593C;                // number of texts so far
char* __builtin_saveregs();             // with this type va_start copies in place, without a call of memcpy
}

// The result stays valid for the next seven calls. A text must be shorter than 0x200 characters.
extern "C" char* CMenuItem__Printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(lbl_803DB048[lbl_8040593C & 7], format, args);
    return lbl_803DB048[lbl_8040593C++ & 7];
}
