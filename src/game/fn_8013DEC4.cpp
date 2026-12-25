#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
#include "math/vec.h"
#include "game/vtab.h"
struct Mode { char pad[0xc]; VS4(a) virtual int Get(); };   // vptr +0xc, entry 4
struct Mount : Mode { S32 p10[2]; S32 kind; char p1c[0x18]; F32 heading; char p38[0x104 - 0x38]; U32 flags; };
struct Actor { char p0[0x64]; Vec3f vel; char p70[0x10]; GP(Mount) mount; int Kind() { int k; if (!mount) k = 0; else k = mount->Get(); return k; } };
struct Player { char p0[0x80]; GP(Mount) mount; char p84[0x5bc4 - 0x84]; GP(Actor) ridden; };
struct Tune { char p0[0x64]; F32 dead; };
struct Out {
    char p0[0x128]; GP(Tune) tune; char p12c[0x27e4 - 0x12c]; S32 yMode; F32 yB, yA, yT; S32 xMode; F32 xV, xS; char p2800[0x2c]; S32 surface;
    void SetY(int m, float t) { yMode = m; yT = t; }
    void SetY(int m, float t, float b, float a) { yMode = m; yT = t; yA = a; yB = b; }
    void SetX(int m, float v) { xMode = m; xV = v; }
};
struct Level { S32 f0; S32 id; };
struct Glob { char p0[0x3a0]; GP(Level) level; };
struct State { GP(Player) player; char p4[0xec]; GP(Out) out; char pf4[0x10]; S32 fixed; F32 speed; };
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern Glob* lbl_80404F64;
int fn_80119DC0(float, float);
float fn_80119E68(float, float);
float fn_80119DF0(float, float);
float fn_80102308(Mount*);
float fn_800FA5F0(Mount*);
float fn_80140D4C(char*, int);
float fn_8018C24C(float, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// Player move command from the stick (x, y) and a speed scale: writes the mode (+0x27e4), heading (+0x27ec),
// forward amount (+0x27e8), turn (+0x27f0) and the two follow-up values (+0x27f4, +0x27f8) into the controller block
// at p+0xf0.
extern "C" void fn_8013DEC4(State* p, float x, float y, float scale)
{
    Actor* actor = p->player->ridden;
    int mode = 0;
    if (lbl_80404F64->level->id == 0x1c) y = 0.0f;
    if (!fn_80119DC0(x, y) && actor) mode = actor->Kind();
    if (mode == 6 && lbl_80404F64->level->id == 0xc) y = fabsf(x) * -0.09f;
    if (p->fixed) {
        p->out->SetY(3, 0.0f);
        p->out->SetX(0, p->speed);
    } else if (mode == 1 || mode == 6 || mode == 9 || mode == 0xa || mode == 0x14 || mode == 0xd || mode == 0xc || mode == 0x10) {
        if (!(p->player->mount->flags & 0x1000)) {
            float dead = p->out->tune->dead;
            float len = fn_80119E68(x, y);
            float ang;
            if (mode == 0x10) {
                Mount* m = actor->mount;
                float a = fn_80119DF0(x, y);
                ang = WrapPi(m->heading + a);
            } else if (mode != 0xa && mode != 0xd && mode != 0xc) {
                ang = WrapPi(Atan2(-actor->vel.x, -actor->vel.z) + fn_80119DF0(x, y));
            } else if (mode == 0xc || mode == 0xd) {
                if (actor->mount->kind == 2 || actor->mount->kind == 5 || mode == 0xc)
                    ang = WrapPi(Atan2(-actor->vel.x, -actor->vel.z) + fn_80119DF0(x, y));
                else if (actor->mount->kind == 7)
                    ang = WrapPi(fn_80102308(actor->mount) + fn_80119DF0(x, y));
                else ang = 0.0f;
            } else ang = WrapPi(fn_800FA5F0(actor->mount) + fn_80119DF0(x, y));
            if (len < dead) {
                p->out->SetY(0, 0.0f, len / dead, ang);
                p->out->SetX(0, 0.0f);
            } else {
                p->out->SetY(0, 0.0f, 1.0f, ang);
                if (p->player->mount->flags & 0x8000) p->out->SetX(0, 0.0f);
                else p->out->SetX(0, scale * (len - dead) / (1.0f - dead));
            }
        } else {
            p->out->yMode = 5;
            p->out->SetX(0, 0.0f);
        }
    } else {
        float turn = fn_80140D4C((char*)&p->out->tune, p->out->surface);
        if (fabsf(x) < 0.0001f) x = 0.0f;
        p->out->SetY(3, -x * turn);
        p->out->SetX(0, y * scale);
    }
}
