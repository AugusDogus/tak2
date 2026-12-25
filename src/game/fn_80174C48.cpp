// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff_c: nullish=fn_80171538 zeroish=fn_8017271C,fn_8017277C frange=8
#include "port/types.h"
#include "math/vec.h"
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
};
struct Tracker {                         // trick tracker
    S32 state;
    GP(char) anim;
    int State() const { return state; }
    char* Current() const { return anim; }
};

struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded, course, wasGrounded, m960, offTrack, m968;   // +0x954
    char pad96c[0x9cc - 0x96c];
    F32 baseSpeed;                       // +0x9cc
    char pad9d0[0x9d8 - 0x9d0];
    F32 turn;                            // +0x9d8
    char pad9dc[0x9e4 - 0x9dc];
    F32 grip, maxSpeed;                  // +0x9e4
    char pad9ec[0x9fc - 0x9ec];
    F32 liftDist;                        // +0x9fc
    char pada00[0xa54 - 0xa00];
    F32 maxLean, lean;                   // +0xa54
    Tracker tracker;                     // +0xa5c
    char pada64[0xbec - 0xa64];
    F32 speed;                           // +0xbec
    char padbf0[0xca0 - 0xbf0];
    F32 dist[7];                         // +0xca0
};
struct HitRec {
    S32 obj, sub;
    Vec3f pos, nrm;                      // +8
    S16 mat;
    U8 surf;                             // +0x22
    char rest[0x44 - 0x24];
    HitRec() { sub = 0; }
};
struct Surface {
    S32 id;
    F32 grip;                            // +4
    char pad8[0x14 - 8];
    F32 speed;                           // +0x14
};
extern "C" {
extern GP(char) lbl_8040513C;
extern F32 lbl_80406F88;                 // degrees to radians
int fn_80171538(Ride*, Vec3f*, Vec3f*, HitRec*, F32*, int);   // out a4=18 a5=1   (ground probe)
int fn_8017271C(Ride*, HitRec*);
int fn_8017277C(Ride*, HitRec*);
Vec3f fn_80171310(Ride*, int);           // out a1=3
Surface* fn_80149DD0(char*, int, int);
float fn_8018D25C(float);                // cos
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Board ride: ground contact. Probes the ground under the rider, decides whether the board leaves the ground (lifted
// nose, slow speed, height over the ground) or lands on it (falling against a slope that is not too steep), and sets
// the speed limit from the surface under the board.
extern "C" void fn_80174C48(Ride* s, float dt)
{
    PORT_TEMP0(HitRec, rec);
    Vec3f up(0.0f, 1.0f, 0.0f);
    PORT_TEMP0(F32, depth);
    int hit;
    {
        PORT_TEMP(Vec3f, at)(s->player->pos);
        PORT_TEMP(Vec3f, dir)(up);
        hit = fn_80171538(s, &at, &dir, &rec, &depth, 0);
    }
    if (hit && fn_8017271C(s, &rec) && !s->tracker.Current()) s->offTrack = 1;
    else s->offTrack = 0;
    if (s->m968) s->offTrack = 1;
    if (s->grounded) {
        int lift = 1;
        for (int i = 0; i < 3; i++)
            if (!(s->dist[i] >= 5000.0f) && !(s->dist[i] >= s->dist[3])) lift = 0;
        if (!((s->dist[2] - s->dist[3]) * 0.5f + (s->dist[1] - s->dist[3]) * 0.35f + (s->dist[0] - s->dist[3]) * 0.15f >= s->liftDist) && !(s->dist[3] >= 0.5f) && s->wasGrounded) lift = 0;
        if (!(__builtin_fabsf(s->speed) >= 2.0f)) lift = 0;
        if (!(__builtin_fabsf(s->speed) >= 10.0f) && s->m968) lift = 0;
        if (!(depth <= 1.0f)) lift = 1;
        if (s->tracker.State() == 3) lift = 1;
        if (hit && !fn_8017277C(s, &rec) && !s->tracker.Current()) lift = 1;
        if (lift && !s->tracker.Current()) s->grounded = 0;
    } else if (s->tracker.State() != 1 || !s->tracker.Current()) {
        if (hit && !(depth >= 0.0f)) {
            Vec3f vel = fn_80171310(s, 0);
            if (!(Dot(vel, rec.nrm) > 0.0f)) {
                int ok = 1;
                if (!fn_8017277C(s, &rec)) ok = 0;
                Vec3f dir(0.0f, 1.0f, 0.0f);
                if (ok && (!s->offTrack || !(Dot(rec.nrm, dir) <= fn_8018D25C(lbl_80406F88 * 85.0f)))) s->grounded = 1;
            }
        }
        if (s->tracker.State() == 2) s->grounded = 1;
    }
    if (s->grounded && s->tracker.State() != 2 && hit) {
        float old = s->maxSpeed;
        Surface* f = fn_80149DD0(lbl_8040513C, s->course, rec.surf);
        s->grip = f->grip;
        s->baseSpeed = f->speed;
        float k = s->baseSpeed * 0.05f - s->baseSpeed;
        float x = s->grip - 0.25f;
        k *= 1.0f / 7.75f;
        s->maxSpeed = x * k + s->baseSpeed;
        if (!(s->maxSpeed >= 1.0f)) s->maxSpeed = 1.0f;
        float a = s->maxLean * s->turn;
        float lim = lbl_80406F88 * 60.0f;
        if (!(a <= lim))
            s->maxSpeed = (a - lim) / (lbl_80406F88 * 180.0f - lim) * (s->maxSpeed * (1.0f / 6.0f) - s->maxSpeed) + s->maxSpeed;
        if (!(s->maxSpeed <= old)) {
            float step = dt * 5.0f;
            if (!(s->maxSpeed - old <= step)) s->maxSpeed = old + step;
        }
    }
}
