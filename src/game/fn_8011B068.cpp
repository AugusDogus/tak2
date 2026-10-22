#include "port/types.h"
struct E { GP(char) name; char pad[0x18]; S32 v; char pad2[0x40]; };
extern "C" E lbl_80358C2C[];
extern "C" const char lbl_80351EC0[];
extern "C" int fn_80190C20(char*, const char*);
extern "C" int fn_8011B068(char* p, char* name) { if (name && *(U8*)name) { for (int i = 0; fn_80190C20(lbl_80358C2C[i].name, lbl_80351EC0); i++) if (!fn_80190C20(lbl_80358C2C[i].name, name)) return lbl_80358C2C[i].v; } return -1; }
