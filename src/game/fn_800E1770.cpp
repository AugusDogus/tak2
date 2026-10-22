// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92000000,0x803C609C=2,0x92000000=0x92100000,0x92000004=0x92200000,0x921009a4=1,0x922009a4=0,0x921009a8=0x92400000,0x92400038=0x461c4000 PPC_RET=fn_8006687C=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92000000,0x803C609C=2,0x92000000=0x92100000,0x92000004=0x92200000,0x921009a4=1,0x922009a4=1,0x921009a8=0x92400000,0x922009a8=0x92400000,0x92400038=0x3a83126f PPC_RET=fn_8006687C=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92000000,0x803C609C=3,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0x92100000,0x921009a4=1,0x922009a4=1,0x921009a8=0x92400000,0x922009a8=0x92400000 PPC_RET=fn_8006687C=0x92300000 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x803C609C=0
// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the global creature list is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
struct List { GP(GP(char)) items; S32 count; };
extern List lbl_803C6098;                // creatures of this kind
extern char* lbl_80404F64;
extern char lbl_8035D758[];              // debug format
char* fn_8006687C(void*, Vec3f*, Vec3f*);  // in a2=3 out a3=3   target near point
float fn_8018CF54(float);                // sqrt
void fn_801B77D8(char*, ...);            // debug print
}
struct Brain { char pad[0x18]; VS1(a) virtual void Message(S32 id, S32 arg, char* from); };
// Alerts every active creature of the list (+0x9a4 set) whose nearest target lies within its notice range
// (config +0x9a8 -> +0x38): its brain (+0x194) gets message 0xf with the target. `tag` only labels the debug print.
extern "C" void fn_800E1770(char* tag)
{
    for (S32 i = 0; i < lbl_803C6098.count; i++) {
        char* c = lbl_803C6098.items[i];
        if (F(S32, c, 0x9a4) == 0) continue;
        Vec3f p = F(Vec3f, c, 0x34);
        Vec3f q = p;
        PORT_TEMP0(Vec3f, out);
        char* t = fn_8006687C(lbl_80404F64, &q, &out);
        q = F(Vec3f, t, 0x34);
        float dx = q.x - p.x, dy = q.y - p.y, dz = q.z - p.z;
        float d2 = dx * dx + dy * dy + dz * dz;
        float dist = fn_8018CF54(d2);
        fn_801B77D8(lbl_8035D758, tag, dist, F(F32, F(GP(char), lbl_803C6098.items[i], 0x9a8), 0x38));
        c = lbl_803C6098.items[i];
        float r = F(F32, F(GP(char), c, 0x9a8), 0x38);
        if (!OGe(d2, r * r)) ((Brain*)(c + 0x194))->Message(0xf, 0, t);
    }
}
