#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct TypeId { S32 value, mask; };
struct M33 {
    F32 m[9];
    M33& operator=(const M33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Track {
    U16 a, b, c, d;
    S32 time;
    S32 on;
    S32 f10;
};
struct Anim {
    S32 id;
    char pad4[0x104];
    Track tracks[4];
    char pad158[0x20];
    S32 cur[4];
    S32 speed[4];
    S32 next[4];
};
struct Target {
    S32 kind;
    char pad4[0x104];
    S32 id;
};
struct Base {
    char pad0[0x28];
    GP(Target) target;
    char pad2c[4];
    VS8(a) VS8(b) VS4(c)
    virtual void Reset();
};
struct Obj : Base {
    Vec3f pos;
    M33 rot;
    Vec3f v64;
    Vec3f v70;
    char pad7c[4];
    GP(Anim) anim;
    char pad84[4];
    S32 f88, f8c, f90, f94;
    char pad98[0x74];
    S32 f10c;
    char pad110[4];
    F32 f114;
    char pad118[0xc];
    S32 f124;
};
struct Save {
    Vec3f pos;
    Vec3f v64;
    Vec3f v70;
    M33 rot;
    F32 f114;
    S32 f10c;
    S32 id;
    Track tracks[4];
    S32 on[4];
    S32 cur[4];
    S32 next[4];
    S32 speed[4];
    S32 size;
    S32 target;
    S32 f90;
    U32 f88 : 1;
    U32 f8c : 1;
    U32 f94 : 1;
};
extern "C" {
extern TypeId kClass_Actor[];
int fn_8023D0B8(Obj*);
int fn_8023D0C0(Obj*);
int fn_802A5FA4(Anim*, char*);
Target* fn_802A5D44(int);
int AnimScript__GetPreRestoreEntryPoint(Anim*, int);
int AnimScript__GetPostRestoreEntryPoint(Anim*, int);
int AnimScript__CallActorLabelWithResult(Anim*, int, int, int);
int AnimScript__RestoreState(Anim*, char*, int);
void fn_802A6700(Anim*, int, int, int, int);
}
// Saves the object with its animation state to a buffer, or restores it. Returns the size of the record.
extern "C" int fn_8023D11C(Obj* o, Save* s, int save)
{
    Anim* a = o->anim;
    if (save) {
        s->pos = o->pos;
        s->v64 = o->v64;
        s->v70 = o->v70;
        s->rot = o->rot;
        s->f114 = o->f114;
        s->f10c = o->f10c;
        s->f90 = o->f90;
        s->f88 = o->f88;
        s->f8c = o->f8c;
        s->f94 = o->f94;
        s->id = o->anim->id;
        s->size = 0;
        s->target = 0;
        Target* t = o->target;
        if (t && (t->kind & kClass_Actor[0].mask) == kClass_Actor[0].value)
            s->target = t->id;
        for (int i = 0; i < 4; i++) {
            s->cur[i] = a->cur[i];
            s->next[i] = a->next[i];
            s->speed[i] = a->speed[i];
            s->tracks[i].time = a->tracks[i].time;
            s->tracks[i].d = a->tracks[i].d;
            s->tracks[i].c = a->tracks[i].c;
            s->tracks[i].b = a->tracks[i].b;
            s->tracks[i].a = a->tracks[i].a;
            s->on[i] = a->tracks[i].on;
        }
        s->size = fn_802A5FA4(o->anim, (char*)s + fn_8023D0B8(o));
    } else {
        o->pos = s->pos;
        o->v64 = s->v64;
        o->v70 = s->v70;
        o->rot = s->rot;
        o->f114 = s->f114;
        o->f10c = s->f10c;
        o->f90 = s->f90;
        o->f88 = s->f88;
        o->f8c = s->f8c;
        o->f94 = s->f94;
        o->anim->id = s->id;
        o->target = 0;
        if (s->target)
            o->target = fn_802A5D44(s->target);
        o->Reset();
        int r = -2;
        int k = AnimScript__GetPreRestoreEntryPoint(o->anim, 3);
        if (k != -1)
            r = AnimScript__CallActorLabelWithResult(o->anim, k, o->f124, 0);
        if (r == -2) {
            AnimScript__RestoreState(o->anim, (char*)s + fn_8023D0B8(o), s->size);
            for (int i = 0; i < 4; i++) {
                a->cur[i] = s->cur[i];
                a->next[i] = s->next[i];
                a->speed[i] = s->speed[i];
                if (s->on[i])
                    fn_802A6700(a, a->cur[i], a->next[i], a->speed[i], -1);
                a->tracks[i].time = s->tracks[i].time;
                a->tracks[i].d = s->tracks[i].d;
                a->tracks[i].c = s->tracks[i].c;
                a->tracks[i].b = s->tracks[i].b;
                a->tracks[i].a = s->tracks[i].a;
            }
        }
        k = AnimScript__GetPostRestoreEntryPoint(o->anim, 3);
        if (k != -1)
            AnimScript__CallActorLabelWithResult(o->anim, k, o->f124, 1);
    }
    return fn_8023D0C0(o);
}
