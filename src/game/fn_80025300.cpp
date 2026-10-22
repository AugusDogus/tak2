#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern S32 lbl_8040594C;
extern GP(char) lbl_80405778;              // object list
extern char lbl_803D53E4[];             // named point table
extern Vec3f lbl_803BEDD4;              // wave centre (initialised on first use)
extern S32 lbl_80405B64;                // ... its init flag
extern float lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
int fn_802AB650(void*, void*);
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
int fn_8018E650(char*, const char*, ...);     // sprintf
Vec3f* fn_801CC020(void*, const char*, int);  // find named point
char* fn_800E1B18(void* mem, int, int, int, int, int, void*, Vec3f* pos, float, int);  // object ctor
void fn_80253E3C(void* list, void* obj);  // add object
void fn_800E7118(char*);
}
struct ObjMem { char data[0x2c0c]; };
struct RingEnt { GP(char) obj; char pad[0x14]; };
struct Ring {
    GP(RingEnt) data;
    S32 count;
    RingEnt& Get(int i) {
        while (i < 0) i += count;
        while (i >= count) i -= count;
        return data[i];
    }
};
struct Group { S32 pad; Ring ring; };
extern "C" Group* fn_800B6220(int);   // find group by id

static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Script (wave, spawn): optionally spawn three objects on a radius-10 circle around the wave
// centre (0, -4.3, 0), facing inward; then place the wave group's members around the player,
// keeping their offsets from "Wave<n>_StartPositions" (or on a radius-6 circle if it is missing).
extern "C" void fn_80025300(char* a, void* b) {
    int wave = fn_802AB650(a, b);
    int spawn = fn_802AB650(a, b) != 0;
    if (spawn) {
        if (!lbl_80405B64) {
            lbl_803BEDD4.Set(0.0f, -4.3f, 0.0f);
            lbl_80405B64 = 1;
        }
        for (int i = 0; i < 3; i++) {
            float ang = (float)i * lbl_80406F6C * 0.33333334f;
            Vec3f off;
            off.x = fn_8018D424(ang) * 10.0f;
            off.z = fn_8018D25C(ang) * 10.0f;
            off.y = 0.0f;
            Vec3f pos(lbl_803BEDD4.x + off.x, lbl_803BEDD4.y + off.y, lbl_803BEDD4.z + off.z);
            float h = ang + lbl_80406F68;
            if (h > 1000.0f || h < -1000.0f) h = 0.0f;
            h = WrapPi(h);
            char* o = fn_800E1B18(new ObjMem, 0, 0, 0, lbl_8040594C, F(int, lbl_80404F64, 0x1be8),
                                  lbl_80404F64 + 0x20, &pos, h, -1);
            fn_80253E3C(lbl_80405778, o);
            F(int, o, 0x88) = 1;
            fn_800E7118(o);
        }
    }
    Group* g = fn_800B6220(wave);
    if (g) {
        char* p = Player0();
        char name[0x20];
        fn_8018E650(name, "Wave%d_StartPositions", wave);
        Vec3f* start = fn_801CC020(lbl_803D53E4, name, 0);
        Ring* r = &g->ring;
        for (int i = 0; i < r->count; i++) {
            char* o = r->Get(i).obj;
            Vec3f d;
            if (start) {
                d = F(Vec3f, o, 0x34) - *start;
            } else {
                float ang = (float)i * lbl_80406F6C / (float)r->count;
                d.x = fn_8018D424(ang) * 6.0f;
                d.z = fn_8018D25C(ang) * 6.0f;
            }
            d.y = 0.0f;
            F(Vec3f, o, 0x34) = F(Vec3f, p, 0x34) + d;
            F(Vec3f, o, 0xa84) = F(Vec3f, o, 0x34);
        }
    }
}
