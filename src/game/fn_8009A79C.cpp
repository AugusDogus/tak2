#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x80352b68
// ppcdiff-run: PPC_ARGS=a1=0x80358890
// ppcdiff-run: PPC_ARGS=a1=0x80351ec0
struct E { GP(char) name; char pad[0x5c]; };
extern "C" E lbl_80358C2C[];
extern "C" int fn_80190C20(char*, char*);
extern "C" int fn_8009A79C(char* name) { if (name && *(U8*)name) { E* e = lbl_80358C2C; for (int i = 0; i < 0x36; i++) if (!fn_80190C20((e++)->name, name)) return i; } return -1; }
