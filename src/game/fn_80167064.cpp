#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_8036E748[];          // vtable of the rumble kick
struct Kick {
    F32 time;
    GP(char) vt;
    Vec3f dir;
    Kick(float t, Vec3f d) : time(t), vt(lbl_8036E748), dir(d) {}
};
struct Mode15 { char p0[0xb4]; };
struct Game {
    char p0[0x3600];
    Mode15 mode15[4];
};
struct Actor {
    char p0[0x80];
    GP(char) model;
    char p84[0x60fc - 0x84];
    S32 pad;
};
struct Tuning {
    S32 f0;
    S32 mute;
    char p8[0x48 - 8];
    F32 fullSpeed;
    F32 medium, loud;
    F32 volume;
    char p58[0x7c - 0x58];
    F32 wood, stone, sand, dirt, wetBeach, slow;
    int Mute() const { return mute ? 1 : 0; }
};
struct FloatRide {
    GP(Actor) actor;
    char p4[0x70 - 4];
    Vec3f vel;
    char p7c[0x34c - 0x7c];
    GP(Tuning) tuning;
    const Vec3f& Vel() const { return vel; }
};
extern "C" {
extern GP(void) gSurfaces;            // name table
extern GP(Game) gWorld;            // game globals
int CSurfaceTable_FindType(void*, const char*, int);        // name id
int ts_GetCurrentScript(char*, int);
int sprintf(char*, const char*, ...);
void fn_80167D8C(FloatRide*, const char*, int, float);
void fn_80106D1C(Mode15*, int, float);
int fn_80106BA0(Mode15*, int, Kick*, float, float);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Abs(float x) { return __builtin_fabs(x); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Float (raft) hits a surface of material `mat` with contact normal n. Strength = |n . velocity| / cfg+0x48 (up to
// 1). Unless muted (cfg+4) or already playing, the crash sound for the material ("Float_Crash[_Material]" + a size
// letter A/B/C by loudness thresholds) is started; then, except on "Slow" surfaces, a controller rumble kick along the
// normal. Feathers and pickups are ignored.
extern "C" void fn_80167064(FloatRide* s, int mat, int unused, Vec3f* n)
{
    if (mat == CSurfaceTable_FindType(gSurfaces, "Feather", -1) || mat == CSurfaceTable_FindType(gSurfaces, "pickup", -1)) return;
    float str = Min(Abs(Dot(*n, s->Vel())) / s->tuning->fullSpeed, 1.0f);
    int rumble = 1;
    if (!s->tuning->Mute()) {
        if (ts_GetCurrentScript(s->actor->model, 0) == 0x5000) return;
        const char* name = "Float_Crash";
        float vol = s->tuning->volume;
        if (mat == CSurfaceTable_FindType(gSurfaces, "Wood", -1) || mat == CSurfaceTable_FindType(gSurfaces, "CamNoCollide", -1)) {
            name = "Float_Crash_Wood";
            vol = s->tuning->wood;
        } else if (mat == CSurfaceTable_FindType(gSurfaces, "Stone", -1)) {
            name = "Float_Crash_Stone";
            vol = s->tuning->stone;
        } else if (mat == CSurfaceTable_FindType(gSurfaces, "sand", -1)) {
            name = "Float_Crash_Sand";
            vol = s->tuning->sand;
        } else if (mat == CSurfaceTable_FindType(gSurfaces, "Dirt", -1)) {
            name = "Float_Crash_Dirt";
            vol = s->tuning->dirt;
        } else if (mat == CSurfaceTable_FindType(gSurfaces, "wetbeach", -1)) {
            name = "Float_Crash_WetBeach";
            vol = s->tuning->wetBeach;
        } else if (mat == CSurfaceTable_FindType(gSurfaces, "Slow", -1)) {
            name = "Float_Crash_Slow";
            vol = s->tuning->slow;
            rumble = 0;
        }
        int size = 'C';
        if (!(vol <= s->tuning->medium)) size = 'B';
        if (!(vol <= s->tuning->loud)) size = 'A';
        char buf[100];
        sprintf(buf, "%s%c", name, size);
        fn_80167D8C(s, buf, 0x5000, vol * str);
    }
    if (rumble) {
        fn_80106D1C(&gWorld->mode15[s->actor->pad], 8, 0.0f);
        Mode15* mode = &gWorld->mode15[s->actor->pad];
        Kick* k = new Kick(0.125f, *n * Min(str, 5.0f) * -0.1f);
        fn_80106BA0(mode, 8, k, 1.0f, 0.0f);
    }
}
