#include "port/types.h"
extern "C" void fn_802CEAE0(void*);

// Forward to the dialog at +0xab0c.
extern "C" void fn_8004BEB4(char* w) { fn_802CEAE0(w + 0xab0c); }
