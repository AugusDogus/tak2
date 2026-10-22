#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "math/vec.h"
#include "game/widget.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
// Renderer statistics.
struct Stats { char pad[0x48]; S32 strips; U32 polys; char pad50[0x74 - 0x50]; S32 shadowTris; S32 frustumTris;
               S32 bonesComputed; S32 bonesUpdated; S32 bonesRendered; };
struct HeapInfo { S32 pad; S32 handles; GP(char) base; };
struct CamCtl { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Mode(); };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_8040572C;               // player cameras
extern F32 lbl_80405654;               // frame time
extern F32 lbl_803A9398[];
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F8C;               // radians -> degrees
extern Stats lbl_803D6B0C;
extern HeapInfo lbl_803A6924;
extern S32 lbl_803D6C30;                 // shadow statistics enabled
extern U32 lbl_80404F54, lbl_80404F58, lbl_80404F5C;   // polys this second / last second / timer
extern char lbl_80350454[];              // "FPS %3.0f (%.0f)"
extern char lbl_80350468[];              // "TakPos: X=%.1f Y=%.1f Z=%.1f"
extern char lbl_80350488[];              // "TakVel: X=%.2f Y=%.2f Z=%.2f Heading=%3.0f"
extern char lbl_8034F520[];              // "%s"
extern char lbl_803504B4[];              // "Strips/Plys/APPS/PPS: %5ld/%8ld/%3.1f/%8ld"
extern char lbl_803504E0[];              // "Bones Comp/Updt/Rend: %4ld/%4ld/%4ld"
extern char lbl_80350508[];              // "Not using Avalanche memory manager"
extern char lbl_8035052C[];              // "Heap:  0x%08x, %d, %d handles"
extern char lbl_8035054C[];              // "Free:  %d bytes, %d handles"
extern char lbl_80350568[];              // "Alloc: %d bytes, %d handles"
extern char lbl_80350584[];              // "High:  %d bytes (%s)"
extern char lbl_8035059C[];              // "On"
extern char lbl_803505A0[];              // "Off"
extern char lbl_803505A4[];              // "Shadow tris/tris in frustum: %d/%d"
char* fn_802D6284(char*, ...);           // format into a static buffer
void fn_802D7018(char*, char*);          // set text
float fn_8018C24C(float, float);         // atan2
char* fn_80100664(int);                  // camera mode name
unsigned fn_801BC6C4(void);              // milliseconds
void fn_801B89A0(S32*, S32*, S32*, S32*);
void fn_801B8A34(int, S32*);
int fn_801B8A68(void);
int fn_801B89E4(void);
void fn_802D2230(char*, char*);          // add child
void fn_802D2A60(char*);
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
#define W(off) ((Widget*)(o + (off)))

// Debug overlay: FPS, player position, velocity and heading, camera mode, renderer and bone
// statistics, heap state and shadow counts (each line when its flag +0x6b08.. or the all flag
// +0x6b04 is set; with the all flag also the eight scrolling message lines) (owns its literals). The original also
// computes a wrapped heading in radians that it never uses (left out).
extern "C" void fn_80059524(char* o)
{
    Globals* g;
    if (F(int, o, 0x6b04) || F(int, o, 0x6b08))
        fn_802D7018(o + 0x41d8, fn_802D6284(lbl_80350454, 1.0f / lbl_80405654, lbl_803A9398[0]));
    if (F(int, o, 0x6b04) || F(int, o, 0x6b0c)) {
        Vec3f pos = F(Vec3f, ((Globals*)lbl_80404F64)->Get(0), 0x34);
        fn_802D7018(o + 0x43c4, fn_802D6284(lbl_80350468, pos.x, pos.y, pos.z));
        Vec3f vel = F(Vec3f, ((Globals*)lbl_80404F64)->Get(0), 0x64);
        if (__builtin_fabsf(vel.x) < 0.001f) vel.x = 0.0f;
        if (__builtin_fabsf(vel.y) < 0.001f) vel.y = 0.0f;
        if (__builtin_fabsf(vel.z) < 0.001f) vel.z = 0.0f;
        F32* m = (F32*)(((Globals*)lbl_80404F64)->Get(0) + 0x40);
        Vec3f fwd(m[6], m[7], m[8]);
        fwd.Normalize();
        float deg = Atan2(-fwd.x, -fwd.z) * lbl_80406F8C;
        fn_802D7018(o + 0x45b0, fn_802D6284(lbl_80350488, vel.x, vel.y, vel.z, deg));
    }
    if (F(int, o, 0x6b04) || F(int, o, 0x6b10)) {
        CamCtl* ctl = F(CamCtl*, lbl_8040572C, 0x80);
        int mode = ctl ? ctl->Mode() : 0;
        fn_802D7018(o + 0x4e2c, fn_802D6284(lbl_8034F520, fn_80100664(mode)));
    }
    if (F(int, o, 0x6b04)) {
        Stats* st = &lbl_803D6B0C;
        unsigned polys = st->polys;
        int strips = st->strips;
        float apps = polys ? (float)polys / (float)strips : 0.0f;
        lbl_80404F54 += polys;
        if (fn_801BC6C4() - lbl_80404F5C > 1000) {
            lbl_80404F5C = fn_801BC6C4();
            lbl_80404F58 = lbl_80404F54;
            lbl_80404F54 = 0;
        }
        W(0x53f0)->SetText(fn_802D6284(lbl_803504B4, strips, st->polys, apps, lbl_80404F58));
        W(0x55dc)->SetText(fn_802D6284(lbl_803504E0, st->bonesComputed, st->bonesUpdated, st->bonesRendered));
        g = (Globals*)lbl_80404F64;
        if (F(int, g, 0x38c4)) {
            if (!lbl_803A6924.base) {
                W(0x53f0)->SetText(lbl_80350508);
            } else {
                int freeBytes, freeHandles, allocBytes, allocHandles, high;
                fn_801B89A0(&freeBytes, &freeHandles, &allocBytes, &allocHandles);
                fn_801B8A34(0, &high);
                W(0x5018)->SetText(fn_802D6284(lbl_8035052C, lbl_803A6924.base, fn_801B8A68(), lbl_803A6924.handles));
                W(0x5204)->SetText(fn_802D6284(lbl_8035054C, freeBytes, freeHandles));
                W(0x53f0)->SetText(fn_802D6284(lbl_80350568, allocBytes, allocHandles));
                W(0x55dc)->SetText(fn_802D6284(lbl_80350584, high, fn_801B89E4() ? lbl_8035059C : lbl_803505A0));
            }
        }
        if (lbl_803D6C30) W(0x53f0)->SetText(fn_802D6284(lbl_803505A4, lbl_803D6B0C.shadowTris, lbl_803D6B0C.frustumTris));
        for (int i = 0; i <= 7; i++) {
            int k = (F(int, o, 0x6b00) + i) % 8;
            char* w = o + 0x5ba0 + k * 0x1ec;
            fn_802D2230(o, w);
            ((Widget*)w)->SetScale(1.0f, 0.0f);
            ((Widget*)w)->SetPos(608.0f, (float)i * 20.0f + 60.0f);
            ((Widget*)w)->SetRGBA(0xff, 0xff, 0xff, 0xff);
            ((Widget*)w)->SetTextSize(24.0f);
        }
    }
    fn_802D2A60(o);
}
