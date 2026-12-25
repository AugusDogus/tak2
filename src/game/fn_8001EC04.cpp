#include "port/types.h"
// DinkyGames__UpdateProgressMeters and DinkyGames__UpdateProgressMetersWithLaps share one constant pool (.rodata 0x803469F8), so they are one unit.
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((Globals*)gWorld)->Get(i);
}
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float At(Vec3f p);   // +0x20
};
extern "C" float CPath_GetLength(Track*);   // length
struct Meters {
    char pad[0x64];
    F32 vals[2];
    virtual void v0();
    virtual void Update();       // +0x10
};

// Script (meters, player, track): meters value for that player = progress along the track.
extern "C" void DinkyGames__UpdateProgressMeters(char* a, void* b) {
    Meters* m = PORT_PTR(Meters, ts_PopInt(a, b));
    int i = ts_PopInt(a, b);
    Track* t = PORT_PTR(Track, ts_PopInt(a, b));
    char* p = Player(i);
    float at = t->At(F(Vec3f, p, 0x34));
    int idx = F(int, p, 0x60fc);
    float rem = (CPath_GetLength(t) - at) / CPath_GetLength(t);
    m->vals[idx] = 1.0f - rem;
    m->Update();
}

// Script (meters, player, track, laps, prev, lap): lap counter for a looping track. Crossing
// the end (prev > 90%, now < 10%) counts a lap, crossing back undoes one; the meter shows
// (lap + fraction) / laps. Pushes the current track position and the new lap.
extern "C" void DinkyGames__UpdateProgressMetersWithLaps(char* a, void* b) {
    Meters* m = PORT_PTR(Meters, ts_PopInt(a, b));
    int i = ts_PopInt(a, b);
    Track* t = PORT_PTR(Track, ts_PopInt(a, b));
    int laps = ts_PopInt(a, b);
    float prev = ts_PopFloat(a, b);
    int lap = ts_PopInt(a, b);
    char* p = Player(i);
    float at = t->At(F(Vec3f, p, 0x34));
    float len = CPath_GetLength(t);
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
    ts_PushFloat(a, b, at);
    ts_PushInt(a, b, r);
}
