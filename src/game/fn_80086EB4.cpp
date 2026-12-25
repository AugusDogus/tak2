#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" {
extern const Flags lbl_80405C00, lbl_80405BD8;
extern GP(char) gGame;
extern char lbl_8034F4F0[];
extern char lbl_80354F74[];
int ts_GetVarInt(char*, int, char*);
int fn_80055060(char*, char*, char*, int, int, int);
void PersistentData__SetValue(char*, char*, char*, int, int);
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; };
extern "C" Globals* gWorld;
// Pickup setup: kind 1 gets the collectable flags; kind 3 (unless scripted) registers its record for this world.
extern "C" void fn_80086EB4(char* o)
{
    switch (F(int, o, 0x4ec)) {
    case 3: {
        int r = ts_GetVarInt(F(char*, o, 0x80), 3, lbl_80354F74);
        int has = 1;
        if (!r) has = 0;
        if (!has) {
            char* name = F(char*, F(char*, o, 0x80), 0x94) + 0x20;
            if (!fn_80055060(gGame + 0x15c, lbl_8034F4F0, name, gWorld->info->world, 0, 7))
                PersistentData__SetValue(gGame + 0x15c, lbl_8034F4F0, F(char*, F(char*, o, 0x80), 0x94) + 0x20, gWorld->info->world, 0);
        }
        break;
    }
    case 1:
        F(Flags, o, 0x10) |= lbl_80405C00 | lbl_80405BD8;
        break;
    }
}
