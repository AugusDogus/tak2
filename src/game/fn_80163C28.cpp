// ppcdiff-run: --sane PPC_POKE=a1+0x150=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=0,0x92000190=0 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=1,0x92000190=0x92300000 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=1,0x92105bc4=0x92400000,0x92400084=0 PPC_RET=fn_80214620=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=1,0x92105bc4=0x92400000,0x92400084=1 PPC_RET=fn_80214620=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
struct Cam;
struct Meter { char pad[0x1b8]; S32 busy; int Busy() { int r = 1; if (busy == 0) r = 0; return r; } };
struct Player { char pad[0x5bc4]; GP(Cam) cam; char p5bc8[0x5bf8 - 0x5bc8]; GP(Meter) meter; char p5bfc[0x60fc - 0x5bfc]; S32 index; };
struct View { char pad[0x260]; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;            // HUD / game state
void fn_8005559C(char*, int, int, float);
void fn_800FC350(void*);
void fn_801187FC(Player*, int, int, int, int, int);   // start a move
int fn_80214620(void*, int);             // camera mode switch
int fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_80294BF0(void*);
}
struct Pose {
    Vec3f pos;
    Mtx33 rot;
};
static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
struct Cam {
    char pad[0x40];
    Pose cur;
    char modes[0x10];
    GP(void) mode;
    S32 blending;
    F32 blend, t;
    char pad90[4];
    Pose from;
    // switch the camera mode; on success the blend restarts, or from the current pose
    void Switch(int id) {
        if (fn_80214620(modes, id)) {
            t = 0.0f;
            if (blending) { t = blend; from.pos = cur.pos; CopyMtx(from.rot, cur.rot); }
        }
    }
};
struct Aim {
    GP(Player) own;
    char p4[0x150 - 4];
    S32 ended;
    GP(char) model;
    char p158[0x190 - 0x158];
    GP(void) effect;
};
// Ends a player ability's aiming stage (s; owner at +0), once (+0x150): unless the meter (+0x5bf8) is busy the
// owner starts move 0x5f00 and the held model (+0x154) plays 0x400; the letterbox fade ends, the aim effect
// (+0x190) is freed, the camera returns to mode 0xa (restarting its blend) and the player's view slot is reset.
extern "C" void fn_80163C28(Aim* s)
{
    if (s->ended != 0) return;
    s->ended = 1;
    if (!s->own->meter->Busy()) {
        fn_801187FC(s->own, 0x5f00, 0, 0, 0, 1);
        fn_8023B8C8(s->model, 0x400, 0, 0, 0);
    }
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    if (s->effect != 0) {
        fn_80294BF0(s->effect);
        s->effect = 0;
    }
    s->own->cam->Switch(0xa);
    fn_800FC350(lbl_80404F64 + (s->own->index * 0x260 + 0x2d18));
}
