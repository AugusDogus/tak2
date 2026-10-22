#include "port/types.h"
struct LevelInfo { S32 id; GP(const char) name; char pad[0x2c]; };
extern "C" {
extern LevelInfo lbl_80399440[];        // level table
int fn_80190C20(const char*, const char*);   // strcmp
}

// Level id by name, -1 if unknown.
extern "C" int fn_8005383C(void*, const char* name) {
    for (int i = 0; i <= 72; i++)
        if (!fn_80190C20(lbl_80399440[i].name, name)) return lbl_80399440[i].id;
    return -1;
}
