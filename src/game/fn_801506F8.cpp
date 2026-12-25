// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=1 PPC_POKE=a1+0x568=1,a1+0x57c=0,a1+0x5b0=1,a1+0x5b4=3,a1+0x5b8=0,a2+0x80=0x07ffffff
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=0 PPC_POKE=a2+0x80=0xa8000001
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,a3=0 PPC_POKE=a2+0x80=0x50000000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct SwimBase { S32 avatar; VS7(a) virtual void Reset(); };
struct Swim : SwimBase {
    char p8[0xa4];
    F32 fac;
    char pb0[0x4b0];
    S32 f560;
    S32 f564;
    S32 f568;
    F32 f56c;
    Vec3f f570;
    S32 f57c;
    Vec3f f580;
    F32 f58c;
    F32 f590;
    Vec3f f594;
    Vec3f f5a0;
    F32 f5ac;
    S32 f5b0;
    S32 f5b4;
    S32 f5b8;
    char p5bc[0x10];
    F32 f5cc;
    F32 f5d0;
    F32 f5d4;
    F32 f5d8;
    F32 f5dc;
    char p5e0[0x4];
    Vec3f f5e4;
    F32 f5f0;
    char p5f4[0x4];
    Vec3f f5f8;
};
// Snapshot of the motion fields (0x84 bytes).
struct SwimRecord {
    Vec3f v570;
    Vec3f v580;
    Vec3f v594;
    Vec3f v5a0;
    Vec3f v5e4;
    Vec3f v5f8;
    F32 vac;
    F32 v56c;
    F32 v58c;
    F32 v590;
    F32 v5ac;
    F32 v5cc;
    F32 v5d0;
    F32 v5d4;
    F32 v5d8;
    F32 v5dc;
    F32 v5f0;
    S32 kind;
    S32 v560;
    S32 v564;
    U32 v568 : 1;
    U32 v57c : 1;
    U32 v5b0 : 1;
    U32 v5b4 : 1;
    U32 v5b8 : 1;
};
extern "C" S32 fn_80150A28(Swim*);              // current sub-state id
extern "C" void fn_80150A48(Swim*, S32);        // set sub-state
extern "C" void fn_801506D8(Swim*);
// Floating (swim) state snapshot: copies the state's motion fields into the record, or restores them from it (after
// the state's Reset), then refreshes with fn_801506D8.
extern "C" void fn_801506F8(Swim* s, SwimRecord* rec, S32 save)
{
    if (save) {
        rec->v570 = s->f570;
        rec->v580 = s->f580;
        rec->v594 = s->f594;
        rec->v5a0 = s->f5a0;
        rec->v5e4 = s->f5e4;
        rec->v5f8 = s->f5f8;
        rec->vac = s->fac;
        rec->v56c = s->f56c;
        rec->v58c = s->f58c;
        rec->v590 = s->f590;
        rec->v5ac = s->f5ac;
        rec->v5cc = s->f5cc;
        rec->v5d0 = s->f5d0;
        rec->v5d4 = s->f5d4;
        rec->v5d8 = s->f5d8;
        rec->v5dc = s->f5dc;
        rec->v5f0 = s->f5f0;
        rec->kind = fn_80150A28(s);
        rec->v560 = s->f560;
        rec->v564 = s->f564;
        rec->v568 = s->f568;
        rec->v57c = s->f57c;
        rec->v5b0 = s->f5b0;
        rec->v5b4 = s->f5b4;
        rec->v5b8 = s->f5b8;
    } else {
        s->Reset();
        fn_80150A48(s, rec->kind);
        s->f570 = rec->v570;
        s->f580 = rec->v580;
        s->f594 = rec->v594;
        s->f5a0 = rec->v5a0;
        s->f5e4 = rec->v5e4;
        s->f5f8 = rec->v5f8;
        s->fac = rec->vac;
        s->f56c = rec->v56c;
        s->f58c = rec->v58c;
        s->f590 = rec->v590;
        s->f5ac = rec->v5ac;
        s->f5cc = rec->v5cc;
        s->f5d0 = rec->v5d0;
        s->f5d4 = rec->v5d4;
        s->f5d8 = rec->v5d8;
        s->f5dc = rec->v5dc;
        s->f5f0 = rec->v5f0;
        s->f560 = rec->v560;
        s->f564 = rec->v564;
        s->f568 = rec->v568;
        s->f57c = rec->v57c;
        s->f5b0 = rec->v5b0;
        s->f5b4 = rec->v5b4;
        s->f5b8 = rec->v5b8;
    }
    fn_801506D8(s);
}
