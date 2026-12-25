// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92000000,0x803C609C=2,0x92000000=0x92100000,0x92000004=0x92200000,0x921009a4=1,0x922009a4=0,0x921009a8=0x92400000,0x92400038=0x461c4000 PPC_RET=fn_8006687C=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92000000,0x803C609C=2,0x92000000=0x92100000,0x92000004=0x92200000,0x921009a4=1,0x922009a4=1,0x921009a8=0x92400000,0x922009a8=0x92400000,0x92400038=0x3a83126f PPC_RET=fn_8006687C=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92000000,0x803C609C=3,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0x92100000,0x921009a4=1,0x922009a4=1,0x921009a8=0x92400000,0x922009a8=0x92400000 PPC_RET=fn_8006687C=0x92300000 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x803C609C=0
// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the global creature list is random
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Creature;
struct Brain { char pad[0x18]; VS1(a) virtual void Message(S32 id, S32 arg, Creature* from); };
struct Config { char p0[0x38]; F32 notice; };
struct Creature {
    char p0[0x34];
    Vec3f pos;                           // 0x34
    char p40[0x194 - 0x40];
    Brain brain;                         // 0x194
    char p1b0[0x9a4 - 0x194 - sizeof(Brain)];
    S32 active;                          // 0x9a4
    GP(Config) cfg;                      // 0x9a8
    Brain* GetBrain() { return &brain; }
};
struct Ptrs { GP(Creature) v[1]; GP(Creature)& operator[](int i) { return v[i]; } };
struct List { GP(Ptrs) data; S32 count; Creature* operator[](int i) { return (*data)[i]; } };
extern "C" {
extern List lbl_803C6098[];                // creatures of this kind
extern GP(char) lbl_80404F64;
Creature* fn_8006687C(void*, Vec3f*, F32*);  // in a2=3 out a3=1   target near point
void fn_801B77D8(const char*, ...);      // debug print
}
// Alerts every active creature of the list (+0x9a4 set) whose nearest target lies within its notice range
// (config +0x9a8 -> +0x38): its brain (+0x194) gets message 0xf with the target. `tag` only labels the debug print.
extern "C" void fn_800E1770(int tag)
{
    for (int i = 0; i < lbl_803C6098[0].count; i++) {
        if (!lbl_803C6098[0][i]->active) continue;
        Vec3f p = lbl_803C6098[0][i]->pos;
        Vec3f q = p;
        F32 out;
        Creature* t = fn_8006687C(lbl_80404F64, &q, &out);
        q = t->pos;
        Vec3f d = q - p;
        float d2 = (d * d).Ref().Sum();
        fn_801B77D8("attack %d on woody at %f hits in %f\n", tag, fn_8018CF54(d2), lbl_803C6098[0][i]->cfg->notice);
        if (d2 >= lbl_803C6098[0][i]->cfg->notice * lbl_803C6098[0][i]->cfg->notice) continue;
        Vec3f dir = q - p;
        lbl_803C6098[0][i]->GetBrain()->Message(0xf, 0, t);
    }
}
