#include "port/types.h"
extern "C" void fn_802CEB14(void*);

// Forward to the dialog at +0xab0c.
extern "C" void fn_8004BEDC(char* w) { fn_802CEB14(w + 0xab0c); }
