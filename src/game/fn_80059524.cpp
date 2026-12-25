#include "port/types.h"
#include "math/vec.h"
#include "game/widget.h"
struct Text : public Widget { char p19c[0x1ec - 0x19c]; };
struct Overlay : public Widget {
    char p19c[0x41d8 - 0x19c];
    Text fps;                               // +0x41d8
    Text posText;                           // +0x43c4
    Text velText;                           // +0x45b0
    char p479c[0x4c40 - 0x479c];
    Text cutscene;                          // +0x4c40
    Text camera;                            // +0x4e2c
    Text lines[6];                          // +0x5018
    Text log[8];                            // +0x5ba0
    S32 logStart;                           // +0x6b00
    S32 showAll, showFps, showPos, showCamera;   // +0x6b04
};
struct Actor {
    char pad[0x34];
    Vec3f pos;                              // +0x34
    Mtx33 rot;                              // +0x40
    Vec3f vel;                              // +0x64
};
struct Globals {
    char pad[0x3dc];
    GP(Actor) players[2];
    U32 count;                              // +0x3e4
    char pad3e8[0x38c4 - 0x3e8];
    S32 showHeap;                           // +0x38c4
    Actor* Get(unsigned i) { return i < count ? players[i] : 0; }
};
// Renderer statistics.
struct Stats {
    char pad[0x48];
    S32 strips; U32 polys;                  // +0x48
    char pad50[0x74 - 0x50];
    S32 shadowTris, frustumTris;            // +0x74
    S32 bonesComputed, bonesUpdated, bonesRendered;
};
struct HeapInfo { S32 pad; S32 handles; GP(char) base; };
struct CamCtl { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Mode(); };
struct Cameras {
    char pad[0x80];
    GP(CamCtl) ctl;                         // +0x80
    int Mode() { int m; if (!ctl) m = 0; else m = ctl->Mode(); return m; }
};
extern "C" {
extern GP(Globals) gWorld;
extern GP(Cameras) gCameraMgr;            // player cameras
extern F32 gSecPerTick;                    // frame time
extern F32 lbl_803A9398[];
extern F32 lbl_80406F68;                    // pi
extern F32 lbl_80406F6C;                    // 2 pi
extern F32 lbl_80406F88;                    // degrees -> radians
extern F32 lbl_80406F8C;                    // radians -> degrees
extern Stats lbl_803D6B0C;
extern HeapInfo gHeapInfo;
extern S32 lbl_803D6C30[];                  // shadow statistics enabled
extern U32 lbl_80404F54, lbl_80404F58, lbl_80404F5C;   // polys this second / last second / timer
const char* CMenuItem_Printf(const char*, ...);  // format into a static buffer
void CTextItem_SetText(Widget*, const char*);     // set text
float atan2f(float, float);            // atan2
const char* CameraModeName(int);               // camera mode name
unsigned fn_801BC6C4(void);                 // milliseconds
void fn_801B89A0(S32*, S32*, S32*, S32*);
int fn_801B8A34(int, S32*);
int fn_801B8A68(void);
int fn_801B89E4(void);
void CMenuItem_AddChild(void*, void*);             // add child
void CMenuItem_Draw(void*);
}
static inline float Atan2(float x, float z) {
    float r;
    if (z == 0.0f) {
        if (x == 0.0f) r = 0.0f;
        else if (!(x <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else {
        r = atan2f(x, z);
    }
    return r;
}
static inline float WrapPi(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Debug overlay: FPS, player position, velocity and heading, camera mode, renderer and bone
// statistics, heap state and shadow counts (each line when its own flag or the all flag is
// set; with the all flag also the eight scrolling message lines).
// The heading in radians is computed and never used, as in the original.
extern "C" void fn_80059524(Overlay* o)
{
    if (o->showAll || o->showFps)
        CTextItem_SetText(&o->fps, CMenuItem_Printf("FPS %3.0f (%.0f)", 1.0f / gSecPerTick, lbl_803A9398[0]));
    if (o->showAll || o->showPos) {
        Vec3f pos = gWorld->Get(0)->pos;
        const Vec3f& p = pos;
        CTextItem_SetText(&o->posText, CMenuItem_Printf("TakPos: X=%.1f Y=%.1f Z=%.1f", p.x, p.y, p.z));
        Vec3f vel = gWorld->Get(0)->vel;
        Vec3f& v = vel;
        if (!(__builtin_fabsf(vel.x) >= 0.001f)) v.x = 0.0f;
        if (!(__builtin_fabsf(vel.y) >= 0.001f)) v.y = 0.0f;
        if (!(__builtin_fabsf(vel.z) >= 0.001f)) v.z = 0.0f;
        Mtx33& m = gWorld->Get(0)->rot;
        Vec3f fwd(m.m[6], m.m[7], m.m[8]);
        fwd.Normalize();
        float deg = Atan2(-fwd.x, -fwd.z) * lbl_80406F8C;
        float rad = WrapPi(deg * lbl_80406F88);
        CTextItem_SetText(&o->velText, CMenuItem_Printf("TakVel: X=%.2f Y=%.2f Z=%.2f Heading=%3.0f", vel.x, vel.y, vel.z, deg));
    }
    if (o->showAll || o->showCamera)
        CTextItem_SetText(&o->camera, CMenuItem_Printf("%s", CameraModeName(gCameraMgr->Mode())));
    if (o->showAll) {
        U32 polys = lbl_803D6B0C.polys;
        int strips = lbl_803D6B0C.strips;
        float apps;
        if (polys) apps = (float)polys / (float)strips;
        else apps = 0.0f;
        lbl_80404F54 += polys;
        if (fn_801BC6C4() - lbl_80404F5C > 1000) {
            lbl_80404F5C = fn_801BC6C4();
            lbl_80404F58 = lbl_80404F54;
            lbl_80404F54 = 0;
        }
        o->lines[2].SetText(CMenuItem_Printf("Strips/Plys/APPS/PPS: %5ld/%8ld/%3.1f/%8ld", strips, lbl_803D6B0C.polys, apps, lbl_80404F58));
        o->lines[3].SetText(CMenuItem_Printf("Bones Comp/Updt/Rend: %4ld/%4ld/%4ld", lbl_803D6B0C.bonesComputed, lbl_803D6B0C.bonesUpdated, lbl_803D6B0C.bonesRendered));
        if (gWorld->showHeap) {
            if (!gHeapInfo.base) {
                o->lines[2].SetText("Not using Avalanche memory manager");
            } else {
                S32 freeBytes, freeHandles, allocBytes, allocHandles, high;
                fn_801B89A0(&freeBytes, &freeHandles, &allocBytes, &allocHandles);
                fn_801B8A34(0, &high);
                o->lines[0].SetText(CMenuItem_Printf("Heap:  0x%08x, %d, %d handles", gHeapInfo.base, fn_801B8A68(), gHeapInfo.handles));
                o->lines[1].SetText(CMenuItem_Printf("Free:  %d bytes, %d handles", freeBytes, freeHandles));
                o->lines[2].SetText(CMenuItem_Printf("Alloc: %d bytes, %d handles", allocBytes, allocHandles));
                o->lines[3].SetText(CMenuItem_Printf("High:  %d bytes (%s)", high, fn_801B89E4() ? "On" : "Off"));
            }
        }
        if (lbl_803D6C30[0]) o->lines[2].SetText(CMenuItem_Printf("Shadow tris/tris in frustum: %d/%d", lbl_803D6B0C.shadowTris, lbl_803D6B0C.frustumTris));
        int first = o->logStart;
        for (int i = 0; i < 8; i++) {
            int k = (first + i) % 8;
            CMenuItem_AddChild(o, &o->log[k]);
            o->log[k].SetScale(1.0f, 0.0f);
            o->log[k].SetPos(608.0f, (float)i * 20.0f + 60.0f);
            o->log[k].SetRGBA(0xff, 0xff, 0xff, 0xff);
            o->log[k].SetTextSize(24.0f);
        }
    }
    CMenuItem_Draw(o);
}
