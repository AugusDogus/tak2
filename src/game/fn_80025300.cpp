#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
extern S32 gShadows;
extern GP(char) gActorMgr;              // object list
extern char gDataPath[];             // named point table
extern float lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
int ts_PopInt(void*, void*);
float sinf(float);               // sinf
float cosf(float);               // cosf
int sprintf(char*, const char*, ...);     // sprintf
Vec3f* NamedPoint__FindByName(void*, const char*, int);  // find named point
void Cast__AddProtagonist(void* list, void* obj);  // add object
void fn_800E7118(char*);
}
static inline float WrapPi(float a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

struct Obj {
    char p0[0x34];
    Vec3f pos;                 // +0x34
    char p1[0x88 - 0x40];
    S32 f88;                   // +0x88
    char p2[0xa84 - 0x8c];
    Vec3f home;                // +0xa84
    char p3[0x2c0c - 0xa90];
    Obj(int, int, int, int, int, void*, Vec3f*, float, int) asm("fn_800E1B18");
    void SetF88(int v) { f88 = v; }
};
struct RingEnt { GP(Obj) obj; char pad[0x14]; };
struct Ring {
    GP(RingEnt) data;
    S32 count;
    int Count() const { return count; }
    int Wrap(int k) const {
        int c = count;
        while (k < 0) k += c;
        while (k >= c) k -= c;
        return k;
    }
    RingEnt& Get(int i) const { i = Wrap(i); return data[i]; }
};
struct Group { S32 pad; Ring ring; };
extern "C" Group* fn_800B6220(int);   // find group by id

static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline int Shadows() { return gShadows; }
static inline int Level(char* g) { return F(int, g, 0x1be8); }
static inline void* World(char* g) { return g + 0x20; }
// Script (wave, spawn): optionally spawn three objects on a radius-10 circle around the wave
// centre (0, -4.3, 0), facing inward; then place the wave group's members around the player,
// keeping their offsets from "Wave<n>_StartPositions" (or on a radius-6 circle if it is missing).
extern "C" void EnemyGroup__SurroundTak(char* a, void* b) {
    int wave = ts_PopInt(a, b);
    int spawn = ts_PopInt(a, b) != 0;
    if (spawn) {
        static Vec3f centre(0.0f, -4.3f, 0.0f);
        for (int i = 0; i < 3; i++) {
            float ang = (float)i * lbl_80406F6C * 0.33333334f;
            float y = 0.0f;
            Vec3f off(sinf(ang) * 10.0f, y, cosf(ang) * 10.0f);
            Vec3f pos = centre + off;
            Obj* o = new Obj(0, 0, 0, Shadows(), Level(gWorld), World(gWorld), &pos, WrapPi(ang + lbl_80406F68), -1);
            Cast__AddProtagonist(gActorMgr, o);
            o->SetF88(1);
            fn_800E7118((char*)o);
        }
    }
    Group* g = fn_800B6220(wave);
    if (g) {
        Obj* p = (Obj*)Player0();
        char name[0x20];
        sprintf(name, "Wave%d_StartPositions", wave);
        Vec3f* start = NamedPoint__FindByName(gDataPath, name, 0);
        for (int i = 0; i < g->ring.Count(); i++) {
            Obj* o = g->ring.Get(i).obj;
            Vec3f d;
            if (start) {
                d = o->pos - *start;
                SetY(d, 0.0f);
            } else {
                float ang = (float)i * lbl_80406F6C / (float)g->ring.Count();
                d.Set(sinf(ang) * 6.0f, 0.0f, cosf(ang) * 6.0f);
            }
            o->pos = p->pos + d;
            o->home = o->pos;
        }
    }
}
