#include "port/types.h"
extern "C" {
extern GP(void) lbl_80404EA4;
void* dblLoad(const char*, int, int);   // find resource
}

// Look up a resource by name and keep it.
extern "C" void fn_8004F34C(const char* name) {
    lbl_80404EA4 = dblLoad(name, 0, 0);
}
