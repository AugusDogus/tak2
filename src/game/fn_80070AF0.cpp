#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern Levels lbl_803C64B4;
extern S32 lbl_803C64B8[];
extern S32 lbl_803C64BC[];
extern GP(char) lbl_80404EDC;
extern S32 lbl_80404EE4;
extern S32 lbl_80404EE8;
void fn_80052B68(char*);
void fn_80053EC8(char*);
void fn_800680E4(void*, int, int);
}
struct WorldDef { char pad[0x20]; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" WorldDef lbl_80399440[];
struct LevelInfo { S32 pad0; S32 world; char pad8[0x20 - 8]; S32 state; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
static inline void Go(Game* g, char* m0, int lvl)
{
    fn_80052B68(m0);
    float z = 0.0f;
    char* m = lbl_80404EDC;
    F(int, m, 0xe8) = 0;
    F(float, m, 0xe4) = z;
    lbl_80404EE4 = 0;
    fn_800680E4(g, lvl, 0);
}
// Level finished: remember it (unless a 0x80 world), set the end state, then go to world 0x2a
// (first visit of a 0x80 world) or back to the hub 0x34 (owns its literal).
extern "C" void fn_80070AF0(Game* g)
{
    if (!(lbl_80399440[g->info->world].flags & 0x80)) {
        Levels* l = &lbl_803C64B4;
        l->prev = l->cur;
    } else
        lbl_803C64BC[0] = -1;
    if (lbl_80404EE8) g->info->state = 5;
    else g->info->state = 1;
    LevelInfo* in = g->info;
    char* m = lbl_80404EDC;
    int w = in->world;
    int seen;
    if ((lbl_80399440[w].flags & 0x80) && (seen = F(int, m, 0xc8)) == 0 && w != 0x2a) {
        in->state = 7;
        lbl_803C64B8[0] = 0x2a;
        Go(g, m, 0x2a);
    } else {
        fn_80053EC8(m);
        m = lbl_80404EDC;
        F(int, m, 0xc8) = 0;
        lbl_803C64B8[0] = 0x34;
        Go(g, m, 0x34);
    }
}
