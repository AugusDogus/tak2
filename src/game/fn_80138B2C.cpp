#include "port/types.h"
extern "C" void fn_80287308(char*);
extern "C" void fn_80138B2C(char* p) { GP(char)* a = (GP(char)*)(p + 0x2974); unsigned i = 0; int z = 0; for (; i <= 1; i++, a++) { char* h = *a; if (h) { fn_80287308(h); *a = (char*)z; } } }
