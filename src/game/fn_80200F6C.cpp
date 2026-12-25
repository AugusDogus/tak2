// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Flag { S32 bits; Flag() {} Flag(const Flag& o) { bits = o.bits; } };
inline Flag operator|(const Flag& a, const Flag& b) { Flag r; r.bits = a.bits | b.bits; return r; }
struct M33 {
    F32 m[9];
    void SetRotY(float a);
};
struct Node { char pad[0x28]; Vec3f pos; };                                        // 0x34 bytes
struct Link { char pad[0x18]; Vec3f prev, vel; char pad2[0x18]; Vec3f force; char pad3[0x18]; };   // 0x6c bytes
struct Sim {
    char pad0[8]; S32 count; GP(Node) nodes; char pad1[0x38 - 0x10]; GP(void) solver; GP(Link) links;
    char pad2[0x6c - 0x40]; F32 dt;
    Vec3f Vel(int i) const {
        if (IsZero(dt, 1.0f)) return links[i].vel;
        float inv = 1.0f / dt;
        return (nodes[i].pos - links[i].prev).Ref() * inv;
    }
    int Count() const { return count; }
    void SetVel(int i, const Vec3f& v) { links[i].vel = v; }
    void SetForce(int i, const Vec3f& f) { links[i].force = f; }
    void Stop();
};
struct World { virtual int Zone(const Vec3f& p); };
struct Inst { char pad[0x94]; GP(char) anim; char pad2[0xfc - 0x98]; S32 effect; };
struct Rope {
    char pad0[0x14]; Flag layer; char pad1[0x80 - 0x18]; GP(Inst) inst; char pad2[0x248 - 0x84]; S32 hidden;
    char pad3[0x40c - 0x24c]; Sim sim; char pad4[0x5e8 - 0x47c];
    S32 flags, state, cur; GP(Vec3f) pts;      // 0x5e8
    char pad5[0x600 - 0x5f8]; F32 delay, timer; char pad6[0x618 - 0x608];
    F32 yaw; S32 swings; F32 dir; F32 swingTime; S32 kick; F32 power; S32 mode; F32 modeTime;   // 0x618
};
extern "C" {
extern F32 lbl_803D5278[], lbl_803D527C[];    // frame time, time
extern Vec3f lbl_803D613C;                  // zero vector
extern S32 lbl_803D6A94[];
extern const Flag lbl_80405BC4, lbl_80405BF0, lbl_80405BBC;
extern World* lbl_804056B0;
int fn_802A5A0C(Inst*, int, unsigned short);
int fn_80250C20(Rope*);
void fn_80259768(void*);
float fn_8018D424(float);                     // sin
float fn_8018D25C(float);                     // cos
void fn_80200E94(Rope*);
}
inline void M33::SetRotY(float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    m[0] = c; m[1] = 0.0f; m[2] = -s;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = s; m[7] = 0.0f; m[8] = c;
}
inline float LenSqXZ(const Vec3f& v) { return v.x * v.x + v.z * v.z; }
inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
inline void Sim::Stop()
{
    for (int i = 0; i < count; i++) links[i].force.Set(0.0f, 0.0f, 0.0f);
    if (solver) fn_80259768(solver);
}

// Per-frame update of a swinging rope: mode 0 moving, 1 swinging, 2 settling, 3 at rest.
extern "C" void fn_80200F6C(Rope* p)
{
    if (p->inst->effect) fn_802A5A0C(p->inst, 3, (int)(lbl_803D5278[0] * 300.0f + 0.5f));
    if (!fn_80250C20(p) || p->state == 1) {
        p->mode = 0;
    } else if (p->mode != 3 && p->mode != 1) {
        if (p->swings) {
            p->mode = 1;
            p->kick = 1;
        } else {
            int i;
            for (i = 1; i < p->sim.Count(); i++) {
                Vec3f v = p->sim.Vel(i);
                if (LenSqXZ(v) > 0.01f) {
                    p->mode = 0;
                    break;
                }
            }
            if (i >= p->sim.Count()) {
                if (p->mode == 0) {
                    p->modeTime = lbl_803D527C[0];
                    p->mode = 2;
                } else if (!(lbl_803D527C[0] - p->modeTime <= 1.0f)) {
                    p->mode = 3;
                }
            }
        }
    }
    if (p->swings && p->mode == 3) {
        if (lbl_804056B0->Zone(p->sim.nodes[0].pos) <= 2) p->mode = 1;
    }
    if (p->mode == 1) {
        p->swingTime += lbl_803D5278[0];
        if (p->kick || !(p->swingTime <= 1.0f)) {
            Vec3f v = p->sim.Vel(p->sim.Count() - 1);
            float d = LenSqXZ(v);
            if (p->kick || d < 0.05f) {
                p->dir = -p->dir;
                p->swingTime = 0.0f;
                p->sim.Stop();
                for (int i = 0; i < p->sim.Count(); i++) p->sim.SetVel(i, lbl_803D613C);
                p->kick = 0;
            }
        }
        float yaw = p->yaw;
        Vec3f v, f;
        v.Set(0.0f, 0.0f, p->power * p->dir);
        M33 rot;
        rot.SetRotY(yaw);
        f = v * rot;
        for (int i = p->sim.Count() / 2; i < p->sim.Count(); i++) p->sim.SetForce(i, f);
    }
    if (p->flags & 4) {
        if (p->state == 3 && *(S32*)(p->inst->anim + 0xc) != lbl_803D6A94[0]) {
            if (p->flags & 2) {
                p->state = 4;
                p->timer = p->delay;
            } else {
                fn_80200E94(p);
            }
        } else if (p->state == 4 && *(S32*)(p->inst->anim + 0xc) == lbl_803D6A94[0]) {
            p->state = 3;
        }
    }
    if (p->hidden || p->mode != 3 || lbl_804056B0->Zone(p->sim.nodes[0].pos) <= 2)
        p->layer = lbl_80405BC4 | lbl_80405BF0;
    else
        p->layer = lbl_80405BBC;
}
