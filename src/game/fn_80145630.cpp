// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x78=0,a1+0x7c=0,a1+0x80=0,a1+0xac=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a2+0x44=0,a2+0x48=0,a2+0x4c=0,a2+0x50=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_FEWVALS=3
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Obj { char p0[0x108]; S32 id; };
struct Swing;
extern "C" {
int fn_80143D50(Swing* self, Obj* veh);
void fn_80145610(Swing*);
Obj* fn_802A5D44(int);                   // object by save id
}
struct SwingBase { S32 owner; VS7(a) virtual void Restored(); };
struct Swing : SwingBase {
    char p8[0x5c];
    S16 seg;                             // +0x64
    S32 f68;
    S16 f6c;
    F32 f70, f74;
    GP(Obj) veh; GP(Obj) path; GP(Obj) f80;             // +0x78
    F32 f84, f88, f8c;
    char p90[8];
    F32 f98, f9c;
    S16 fa0;
    F32 fa4;
    S32 fa8;
    GP(Obj) fac;
    S32 fb0;
    F32 fb4, fb8, fbc;
    S32 fc0, fc4;
    char pc8[4];
    Vec3f fcc, fd8;
};
struct Record {
    Vec3f v0, vc;
    F32 f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;
    S32 id[4];                           // +0x44
    S32 f54, f58, f5c, f60;
    S16 f64, f66, f68;
#ifdef TAK2_HOST
    U16 bits;
#else
    unsigned flag : 1;
#endif
};
// Saves (save != 0) or restores the vehicle-driving component (s) to/from a 0x6c-byte record: two vectors, eleven
// floats, four words, three shorts, the bit s+0xa8 (bit 0x8000 of the record's +0x68 word) and its four object links
// (s+0x78, +0x7c, +0x80, +0xac) as save ids (object+0x108). A restore re-attaches the vehicle (fn_80143D50) and calls
// the component's virtual slot 7; both directions end with fn_80145610.
extern "C" void fn_80145630(Swing* s, Record* rec, int save)
{
    if (save != 0) {
        rec->v0 = s->fcc;
        rec->vc = s->fd8;
        rec->f18 = s->f70;
        rec->f1c = s->f74;
        rec->f20 = s->f84;
        rec->f24 = s->f88;
        rec->f28 = s->f8c;
        rec->f2c = s->f98;
        rec->f30 = s->f9c;
        rec->f34 = s->fa4;
        rec->f38 = s->fb4;
        rec->f3c = s->fb8;
        rec->f40 = s->fbc;
        rec->id[0] = 0;
        rec->id[1] = 0;
        rec->id[2] = 0;
        rec->id[3] = 0;
        rec->f54 = s->f68;
        rec->f58 = s->fb0;
        rec->f5c = s->fc0;
        rec->f60 = s->fc4;
        rec->f64 = s->seg;
        rec->f66 = s->f6c;
        rec->f68 = s->fa0;
#ifdef TAK2_HOST
        rec->bits = (rec->bits & 0x7fff) | ((s->fa8 & 1) << 15);
#else
        rec->flag = s->fa8;
#endif
        if (s->veh) rec->id[0] = s->veh->id;
        if (s->path) rec->id[1] = s->path->id;
        if (s->f80) rec->id[2] = s->f80->id;
        if (s->fac) rec->id[3] = s->fac->id;
    } else {
        s->fcc = rec->v0;
        s->fd8 = rec->vc;
        s->f70 = rec->f18;
        s->f74 = rec->f1c;
        s->f84 = rec->f20;
        s->f88 = rec->f24;
        s->f8c = rec->f28;
        s->f98 = rec->f2c;
        s->f9c = rec->f30;
        s->fa4 = rec->f34;
        s->fb4 = rec->f38;
        s->fb8 = rec->f3c;
        s->fbc = rec->f40;
        s->f68 = rec->f54;
        s->fb0 = rec->f58;
        s->fc0 = rec->f5c;
        s->fc4 = rec->f60;
        s->seg = rec->f64;
        s->f6c = rec->f66;
        s->fa0 = rec->f68;
#ifdef TAK2_HOST
        s->fa8 = rec->bits >> 15;
#else
        s->fa8 = rec->flag;
#endif
        if (rec->id[0]) s->veh = fn_802A5D44(rec->id[0]);
        if (rec->id[1]) s->path = fn_802A5D44(rec->id[1]);
        if (rec->id[2]) s->f80 = fn_802A5D44(rec->id[2]);
        if (rec->id[3]) s->fac = fn_802A5D44(rec->id[3]);
        fn_80143D50(s, s->veh);
        s->Restored();
    }
    fn_80145610(s);
}
