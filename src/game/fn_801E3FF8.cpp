// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
// Path follower embedded in the actor at +0x40c.
struct Follow {
    S32 f0;
    S32 path;
    char p8[0x98];
    VS8(a) VS3(b) virtual void SetPath(int id);
    int HasPath() { int r = 1; if (path == 0) r = 0; return r; }
    int Path() { return path; }
};
struct Spring { S32 w[17]; };
struct Saved { Spring s; S32 pad[3]; };
struct Rec {
    S32 magic;
    F32 f4;
    S32 size;
    U32 b4b4 : 1;
    U32 b4b0 : 1;
    U32 hasPath : 1;
    U32 hasSpring : 1;
    U32 b4b8 : 1;
};
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x40c - 0x40];
    Follow follow;
    S32 f4b0, f4b4, f4b8;
    char p4bc[0x4d8 - 0x4bc];
    GP(Spring) spring;
    F32 f4dc;
    int HasSpring() { int r = 1; if (spring == 0) r = 0; return r; }
};
extern "C" {
int fn_801E3F88(Actor*);
int fn_8020B73C(Actor*, char*, int);
void* memset(void*, int, unsigned);
int fn_801FF770(Follow*, char*, int);
void* fn_8026C034(void);
int fn_8026C43C(void*, int);
int fn_8026C52C(void*, Vec3f*, int);
}
// Saves (save != 0) or loads the state of the actor to or from the record; returns the bytes used. On load the follower
// moves to the path nearest to the actor in the group of its saved path.
extern "C" int fn_801E3FF8(Actor* o, Rec* rec, int save)
{
    int n;
    if (save) {
        rec->magic = 0x12345678;
        rec->f4 = o->f4dc;
        rec->b4b4 = o->f4b4;
        rec->b4b0 = o->f4b0;
        rec->b4b8 = o->f4b8;
        rec->hasPath = o->follow.HasPath();
        rec->hasSpring = o->HasSpring();
        n = fn_801E3F88(o);
        rec->size = n;
        n += fn_8020B73C(o, (char*)rec + n, save);
        if (rec->hasSpring) {
            Saved* s = (Saved*)((char*)rec + n);
            memset(s, 0, sizeof(Saved));
            s->s = *o->spring;
            n += sizeof(Saved);
        }
        if (rec->hasPath) n += fn_801FF770(&o->follow, (char*)rec + n, save);
        return n;
    } else {
        o->f4dc = rec->f4;
        o->f4b4 = rec->b4b4;
        o->f4b0 = rec->b4b0;
        o->f4b8 = rec->b4b8;
        n = fn_801E3F88(o);
        n += fn_8020B73C(o, (char*)rec + n, 0);
        if (rec->hasSpring) {
            if (!o->spring) o->spring = new Spring;
            *o->spring = *(Spring*)((char*)rec + n);
            n += sizeof(Saved);
        }
        if (rec->hasPath) {
            int q = fn_8026C43C(fn_8026C034(), o->follow.Path());
            if (q) {
                Vec3f pos = o->pos;
                int id = fn_8026C52C(fn_8026C034(), &pos, q);
                if (id != 0 && id != o->follow.Path()) ((Follow*)((char*)o + 0x40c))->SetPath(id);
            }
            n += fn_801FF770(&o->follow, (char*)rec + n, save);
        }
        return n;
    }
}
