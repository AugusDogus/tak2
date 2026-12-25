#include "port/types.h"
struct E { GP(char) name; char pad[0x18]; S32 v; char pad2[0x40]; };
extern "C" E lbl_80358C2C[];
extern "C" int strcasecmp(const char*, const char*);
extern "C" int PickupIdFromName(char* p, char* name)
{
    if (name && *name) {
        const char* s;
        for (int i = 0; strcasecmp(s = lbl_80358C2C[i].name, "none"); i++) {
            if (!strcasecmp(s, name)) return lbl_80358C2C[i].v;
        }
    }
    return -1;
}
