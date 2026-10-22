#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { S32 id; GP(const char) movie; GP(const char) name; char pad[0x28]; };
extern "C" {
extern S32 lbl_80404EFC;
extern char lbl_803BF1A4[][0x32];
extern LevelInfo lbl_80399440[];        // level table
extern char lbl_8034F50C[], lbl_8034F510[], lbl_8034F520[];
void fn_80190DEC(char*, const char*);   // strcpy
int fn_8018E650(char*, const char*, ...);   // sprintf
}

// Name of a warp record (or a fixed text), formatted into one of two alternating buffers.
extern "C" char* fn_80054D50(void*, char* rec, int which) {
    int i = lbl_80404EFC ^= 1;
    if (!rec) fn_80190DEC(lbl_803BF1A4[i], which ? lbl_8034F50C : lbl_8034F510);
    else fn_8018E650(lbl_803BF1A4[i], lbl_8034F520, lbl_80399440[F(int, rec, 0x38)].name);
    return lbl_803BF1A4[lbl_80404EFC];
}
