#include "port/types.h"
#include "game/vtab.h"
struct Wheel {
    char p0[0x880];
    S32 surface;
    char p1[0x8ac - 0x884];
    int Surface() const { return surface; }
};
struct Axle { Wheel wheels[2]; S32 pad[2]; };   // 0x1160
struct Hub { char pad[0x18]; VS1(a) virtual void Send(S32 id, S32 a, S32 b); };
struct Vehicle {
    char p0[0x38];
    F32 y;                  // +0x38
    char p1[0x348 - 0x3c];
    char hub[0x5cc - 0x348];
    Axle axles[2];          // +0x5cc
    char p2[0x2adc - 0x288c];
    S32 f2adc;
    char p3[0x2af8 - 0x2ae0];
    S32 sound;              // +0x2af8
    S32 handle;             // +0x2afc
    char p4[4];
    S32 last[4];            // +0x2b04
    S32 surface;            // +0x2b14
    F32 speed;              // +0x2b18
    char p5[0x2b58 - 0x2b1c];
    S32 s58, s5c, s60, s64, s68, s6c, s70;   // surface ids by class
    char p6[0x2c04 - 0x2b74];
    F32 fallY;              // +0x2c04
    S32 grounded;           // +0x2c08
};
extern "C" {
int fn_800EA4F4(Wheel*);
int fn_800EA53C(Wheel*);
int fn_800EA5E4(Wheel*);
int fn_800EA62C(Wheel*);
int Sfx_Play3D(const char*, Vehicle*, float, float, S32*);
int fn_802648D4(int, int, float);        // sound volume
int fn_8026491C(int, int, float);        // sound pitch
int SfxPlayer__StopVoice(int, S32*);              // stop sound
}
static inline float Clamp(float v, float lo, float hi) {
    if (!(v >= lo)) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
// Vehicle surface handling for its four wheels (two axles): a wheel changing surface switches its dust / splash
// effects by surface class, the rolling loop sound follows the last grounded wheel's surface with volume and pitch
// from the speed, and a vehicle airborne for a 50 unit drop sends message 0x30021.
extern "C" void fn_800E787C(Vehicle* v)
{
    int cur = -1;
    S32 seen[4];
    int sum = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Axle& a = v->axles[i];
            seen[i * 2 + j] = v->axles[i].wheels[j].Surface();
            if (seen[i * 2 + j] != v->last[i * 2 + j]) {
                if (seen[i * 2 + j] == -1 || seen[i * 2 + j] == v->s5c || seen[i * 2 + j] == v->s60 ||
                    seen[i * 2 + j] == v->s68) {
                    fn_800EA62C(&a.wheels[j]);
                    fn_800EA53C(&a.wheels[j]);
                } else if (seen[i * 2 + j] == v->s58 || seen[i * 2 + j] == 0) {
                    fn_800EA62C(&a.wheels[j]);
                    fn_800EA4F4(&a.wheels[j]);
                } else if (seen[i * 2 + j] == v->s64 || seen[i * 2 + j] == v->s70 || seen[i * 2 + j] == v->s6c) {
                    fn_800EA53C(&a.wheels[j]);
                    fn_800EA5E4(&a.wheels[j]);
                }
            }
            if (seen[i * 2 + j] != -1) cur = seen[i * 2 + j];
            v->last[i * 2 + j] = seen[i * 2 + j];
            sum += seen[i * 2 + j];
        }
    }
    if (sum == -4) cur = -1;
    if (cur != v->surface) {
        if (v->handle) {
            SfxPlayer__StopVoice(v->sound, &v->handle);
            v->handle = 0;
        }
        if (cur == v->s60 || cur == v->s5c || cur == v->s68 || cur == 0)
            Sfx_Play3D("rolling_01", v, 0.0f, 0.0f, &v->handle);
        else if (cur == v->s64)
            Sfx_Play3D("rolling_d1", v, 0.0f, 0.0f, &v->handle);
        else if (cur == v->s58 || cur == v->s70 || cur == v->s6c)
            Sfx_Play3D("rolling_d1", v, 0.0f, 0.0f, &v->handle);
    }
    float vol = Clamp(v->speed * 0.045f, 0.0f, 0.55f);
    float pitch = Clamp(v->speed * 3.0f - 24.0f, -24.0f, 24.0f);
    if (cur == -1) vol = 0.0f;
    if (v->sound && v->handle) {
        fn_802648D4(v->sound, v->handle, vol);
        fn_8026491C(v->sound, v->handle, pitch);
    }
    v->surface = cur;
    if (cur == -1) {
        if (v->grounded && v->f2adc == -1 && !(v->y >= v->fallY - 50.0f)) ((Hub*)v->hub)->Send(0x30021, 0, 0);
    } else {
        v->grounded = 1;
        v->fallY = v->y;
    }
}
