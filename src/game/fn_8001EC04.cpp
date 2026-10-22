#include "port/types.h"
// fn_8001EC04 and fn_8001ED1C share one constant pool (.rodata 0x803469F8), so they are one unit.
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((Globals*)lbl_80404F64)->Get(i);
}
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float At(Vec3f p);   // +0x20
};
extern "C" float fn_8026BB1C(Track*);   // length
struct Meters {
    char pad[0x64];
    F32 vals[2];
    virtual void v0();
    virtual void Update();       // +0x10
};

// Script (meters, player, track): meters value for that player = progress along the track.
extern "C" void fn_8001EC04(char* a, void* b) {
    Meters* m = PORT_PTR(Meters, fn_802AB650(a, b));
    int i = fn_802AB650(a, b);
    Track* t = PORT_PTR(Track, fn_802AB650(a, b));
    char* p = Player(i);
    float at = t->At(F(Vec3f, p, 0x34));
    int idx = F(int, p, 0x60fc);
    float rem = (fn_8026BB1C(t) - at) / fn_8026BB1C(t);
    m->vals[idx] = 1.0f - rem;
    m->Update();
}

// Script (meters, player, track, laps, prev, lap): lap counter for a looping track. Crossing
// the end (prev > 90%, now < 10%) counts a lap, crossing back undoes one; the meter shows
// (lap + fraction) / laps. Pushes the current track position and the new lap.
extern "C" void fn_8001ED1C(char* a, void* b) {
    Meters* m = PORT_PTR(Meters, fn_802AB650(a, b));
    int i = fn_802AB650(a, b);
    Track* t = PORT_PTR(Track, fn_802AB650(a, b));
    int laps = fn_802AB650(a, b);
    float prev = fn_802AB6B8(a, b);
    int lap = fn_802AB650(a, b);
    char* p = Player(i);
    float at = t->At(F(Vec3f, p, 0x34));
    float len = fn_8026BB1C(t);
    int r = lap;
    if (prev > len * 0.9f && at < len * 0.1f) r++;
    if (prev < len * 0.1f && at > len * 0.9f) {
        r = lap - 1;
        if (r < 0) r = -1;
    }
    if (r < 0) m->vals[F(int, p, 0x60fc)] = 0.0f;
    else if (r >= laps) m->vals[F(int, p, 0x60fc)] = 1.0f;
    else m->vals[F(int, p, 0x60fc)] = ((float)r + (1.0f - (len - at) / len)) / (float)laps;
    m->Update();
    fn_802AB5A4(a, b, at);
    fn_802AB564(a, b, r);
}
