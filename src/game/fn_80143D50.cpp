// frames pay the rope out (+0xb4 length shrinking with +0x18), re-project the two anchor points into the world and re-attach.
#include "port/types.h"
#include "math/vec.h"
struct Owner { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; };
struct Path { char p0[0x414]; S32 n; char p418[0x1f8]; S32 on; int Count() { return n; } };
struct Follower {
    GP(Owner) o; char p4[4]; Vec3f probe; F32 radius, speed; Vec3f front; char p28[4]; Vec3f back; char p38[0x74];
    GP(Path) path; S32 state; F32 dist, ratio, time; S32 seg, wait, sound; Vec3f toFront, toBack;
};
extern "C" {
extern F32 lbl_803D5280[];               // clock
int fn_802005CC(Path*, Vec3f*, Vec3f*, F32*, float);   // in a2=3 out a3=3 out a4=3
void fn_80200640(Path*);
int fn_80200618(Path*, Vec3f*, int);                   // in a2=3
void fn_8020069C(Path*);
int fn_801444E0(Follower*, Path*);
int fn_801C0D14(int);
void SfxLoop_Stop(S32*);
int fn_801C0A78(const char*, Vec3f*, Vec3f*, S32*);
}
// Into the frame of M (its rows are the axes).
static inline Vec3f Rows(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void Creak(Follower* s)
{
    if (!fn_801C0D14(s->sound)) {
        S32* h = &s->sound;
        SfxLoop_Stop(h);
        fn_801C0A78("rope_creaks", &s->o->pos, &s->o->vel, h);
    }
}
// Attach a rope / tether from the body to a target segment list: first contact finds the attach index and the local offsets, later
// frames pay the rope out (+0xb4 length shrinking with +0x18), re-project the two anchor points into the world and re-attach.
extern "C" int fn_80143D50(Follower* s, Path* path)
{
    if (path->on) {
        if (path != s->path) {
            Vec3f p = s->probe * s->o->rot + s->o->pos;
            Vec3f hit;
            F32 frac;
            int i = fn_802005CC(path, &p, &hit, &frac, s->radius);
            if (i > 0 && i < path->Count() - 1) {
                s->seg = i;
                s->path = path;
                Vec3f loc = Rows(hit - s->o->pos, s->o->rot);
                s->toFront = loc - s->front;
                s->dist = s->toFront.Length();
                if (IsZero(s->dist, 1.0f)) s->toFront.Set(0.0f, 0.0f, 1.0f);
                else s->toFront *= 1.0f / s->dist;
                s->toBack = loc - s->back;
                float l = s->toBack.Length();
                if (IsZero(l, 1.0f)) s->toBack = s->toFront;
                else s->toBack *= 1.0f / l;
                if (IsZero(s->dist, l)) s->ratio = 1.0f;
                else s->ratio = l / s->dist;
                s->state = 2;
                s->time = lbl_803D5280[0];
                s->wait = 0;
                fn_80200640(s->path);
                Creak(s);
                return 1;
            }
        } else {
            if (s->wait == 0) {
                float now = lbl_803D5280[0];
                s->dist -= s->speed * (now - s->time);
                s->time = now;
                if (!(s->dist > 0.0f)) {
                    s->dist = 0.0f;
                    s->wait = 2;
                }
            }
            {
                Path* at = s->path;
                Vec3f p = (s->front + s->toFront * s->dist) * s->o->rot + s->o->pos;
                s->seg = fn_80200618(at, &p, s->seg);
            }
            if (s->seg >= 0) {
                {
                    Path* at = s->path;
                    Vec3f p = (s->back + s->toBack * (s->ratio * s->dist)) * s->o->rot + s->o->pos;
                    fn_80200618(at, &p, s->seg);
                }
                if (s->wait == 0 || --s->wait != 0) {
                    s->state = 2;
                    return 1;
                }
                if (fn_801444E0(s, s->path)) {
                    s->path = 0;
                    s->state = 0;
                    Creak(s);
                    return 1;
                }
            }
            fn_8020069C(s->path);
            s->path = 0;
            s->state = 0;
        }
    }
    return 0;
}
