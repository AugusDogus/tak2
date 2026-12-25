#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern char gEvents[];             // message dispatcher
extern GP(char) gGame;              // globals 2 (+0x54a0 music manager, +0xf0 flag)
extern F32 lbl_803468A0[], lbl_803468A4[], lbl_803468A8[], lbl_803468AC[];
struct TypeId { U32 value, mask; };
extern TypeId kClass_Avatar[];
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);
int fn_80214620(void*, int);            // switch camera mode
void fn_80102178(void*, void*);
void fn_80102158(void*, void*);
}

struct V3 { F32 x, y, z; };
static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}
// Switch camera mode; on success reset the blend, and snap to the stored pose if requested.
static inline void CamSwitch(char* cam, int mode, const F32* blend) {
    if (fn_80214620(cam + 0x70, mode)) {
        F(F32, cam, 0x8c) = *blend;
        if (F(S32, cam, 0x84)) {
            F(F32, cam, 0x8c) = F(F32, cam, 0x88);
            F(V3, cam, 0x94) = F(V3, cam, 0x40);
            Copy9(&F(F32, cam, 0xa0), &F(F32, cam, 0x4c));
        }
    }
}

static inline int LevelA(char* g, char* g2) {
    int ok = 0;
    unsigned fl = gLevels[F(S32, F(GP(char), g, 0x3a0), 0x4)].flags;
    if ((fl & 0x10) || (F(S32, g2, 0xf0) && (fl & 0x40))) ok = 1;
    return ok;
}
static inline int LevelB(char* g) {
    int ok = 0;
    unsigned fl = gLevels[F(S32, F(GP(char), g, 0x3a0), 0x4)].flags;
    if (fl & 0x20) ok = 1;
    else if (fl & 0x2000) ok = 1;
    return ok;
}

// Script (object, time, target): send message 0x30021 (time, at least 0.1) to the object; for a
// player (type kClass_Avatar) without music flag 0x800, and when the level allows it, switch its
// camera to mode 6 looking at the target (or the camera's own point).
extern "C" void TriggerBox__FallDie__Triggered(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float t = ts_PopFloat(a, b);
    if (!(fabsf(t) >= lbl_803468A0[0])) t = lbl_803468A4[0];
    void* target = (void*)ts_PopInt(a, b);
    CEventDispatcher_SendTo(gEvents, 0x30021, &t, F(GP(void), a, 0xc8), o);
    if ((F(U32, o, 0) & kClass_Avatar[0].mask) != kClass_Avatar[0].value) return;
    char* g2 = gGame;
    if (F(U32, F(GP(char), g2, 0x54a0), 0x4c) & 0x800) return;
    if (!(t >= lbl_803468A8[0])) t = lbl_803468A8[0];
    if (LevelA(gWorld, gGame) && !LevelB(gWorld)) return;
    char* cam = F(GP(char), o, 0x5bc4);
    CamSwitch(cam, 6, lbl_803468AC);
    char* m = F(GP(char), cam, 0x80);
    fn_80102178(m, o);
    if (target) fn_80102158(m, target);
    else fn_80102158(m, cam + 0x40);
}
