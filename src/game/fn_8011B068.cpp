#include "port/types.h"
struct E { GP(char) name; char pad[0x18]; S32 v; char pad2[0x40]; };
extern "C" E lbl_80358C2C[];
extern "C" int fn_80190C20(const char*, const char*);
extern "C" int fn_8011B068(char* p, char* name)
{
    if (name && *name) {
        const char* s;
        for (int i = 0; fn_80190C20(s = lbl_80358C2C[i].name, "none"); i++) {
            if (!fn_80190C20(s, name)) return lbl_80358C2C[i].v;
        }
    }
    return -1;
}
