#include "port/types.h"
struct E { GP(char) name; char pad[0x5c]; };
extern "C" E lbl_80358C2C[];
extern "C" int strcasecmp(char*, char*);
extern "C" int fn_8009A79C(char* name) { if (name && *(U8*)name) { int n = 0x36; for (int i = 0; i < n; i++) if (!strcasecmp(lbl_80358C2C[i].name, name)) return i; } return -1; }
