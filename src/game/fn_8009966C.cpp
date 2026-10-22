#include "port/types.h"
extern "C" int fn_80099664(char*);
extern "C" int fn_802A5C14(char*, int);
extern "C" int fn_8009966C(char* p) { int r = fn_80099664(p); return r + fn_802A5C14(p + 0x1c, 3); }
