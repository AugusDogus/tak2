// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000,0x92200164=1 PPC_VRET=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000,0x92200164=0 PPC_VRET=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000 PPC_VRET=3 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000 PPC_VRET=15
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
int fn_80214620(void*, int);             // camera mode switch
}
struct Mat3 {
    F32 m[9];
    Mat3& operator=(const Mat3& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct CamMode { char pad[0xc]; VS4(a) virtual int Id(); };
struct CamModes {
    char pad[0x10];
    GP(CamMode) cur;
    int Id() const { if (!cur) return 0; return cur->Id(); }
};
// One player's camera (0xe0 bytes): current view, mode switch at +0x70, blend timer, view the blend starts from.
struct Camera {
    char pad[0x40];
    Vec3f pos;                           // +0x40
    Mat3 rot;                            // +0x4c
    CamModes modes;                      // +0x70
    S32 blend;                           // +0x84
    F32 blendTime, time;                 // +0x88
    S32 x90;
    Vec3f fromPos;                       // +0x94
    Mat3 fromRot;                        // +0xa0
    char xc4[0x1c];
    void SetMode(int m) {
        if (fn_80214620(&modes, m)) {
            time = 0.0f;
            if (blend) {
                time = blendTime;
                fromPos = pos;
                fromRot = rot;
            }
        }
    }
};
extern "C" GP(Camera) lbl_8040572C;     // camera table, one per player
static inline Camera* PlayerCamera(int player) {
    char* c = (char*)(player * sizeof(Camera));
    c += (int)lbl_8040572C;
    return (Camera*)c;
}
struct Body {                            // rider body
    char pad[0x688];
    F32 input;                           // +0x688
    char pad68c[0x6c4 - 0x68c];
    F32 turn, turnRate;                  // +0x6c4
    F32 lean, leanRate;                  // +0x6cc
    void SetTurn(float a, float r) { turn = a; turnRate = r; }
    void SetLean(float a, float r) { lean = a; leanRate = r; }
};
struct Reading { F32 v[5]; };
struct Meter { char pad[4]; VS1(a) virtual void Read(Reading* out); };
struct Player {
    char pad[0x2d4];
    F32 gravity;
    char pad2d8[0x3ec - 0x2d8];
    GP(Meter) meter;                     // +0x3ec
    char pad3f0[0x60fc - 0x3f0];
    S32 index;                           // +0x60fc
};
struct State {
    GP(Player) player;
    char pad4[0xf0 - 4];
    GP(Body) body;                       // +0xf0
    char padf4[0x140 - 0xf4];
    F32 leanRate, m144, turnRate;        // +0x140
    F32 m14c, m150;
    char pad154[0x164 - 0x154];
    F32 limit;                           // +0x164
    char pad168[0x190 - 0x168];
    F32 a2, a1, a0;
    F32 slope, c3, c2, c1, c0;           // +0x19c
    F32 altK, alt0;
    F32 bias;                            // +0x1b8
    S32 boost;                           // +0x1bc
};
extern "C" void fn_80151F18(Body*);
// Drive and steering targets of the ride state, a copy of fn_8011F11C with two overrides: the stick's magnitude is
// replaced by 1.57 and the computed acceleration by -18 while boosting (the player's camera is then switched to mode
// 15) or 0, so the acceleration's arithmetic is dead. The turn is linear in the stick up to the limit, and beyond it a
// cubic plus the bias, mirrored for negative input.
extern "C" void fn_8017C23C(State* s)
{
    float v = s->body->input;
    float a;
    int neg;
    if (!(v < 0.0f)) {
        a = v;
        neg = 0;
    } else {
        a = -v;
        neg = 1;
    }
    a = 1.57f;
    PORT_TEMP0(Reading, out);
    s->player->meter->Read(&out);
    float acc = (s->a2 * a + s->a1) * a * a + s->a0;
    acc = out.v[0] * acc - (1.0f - out.v[0]) * s->player->gravity * s->leanRate;
    float alt = s->altK * out.v[1] + s->alt0;
    if (alt > acc) acc = alt;
    if (s->boost) {
        s->body->SetLean(-18.0f, s->leanRate);
        if (lbl_8040572C[s->player->index].modes.Id() != 0xf)
            PlayerCamera(s->player->index)->SetMode(0xf);
    } else {
        s->body->SetLean(0.0f, s->leanRate);
    }
    if (!(v > s->limit)) {
        s->body->SetTurn(s->slope * a * v + s->bias, s->turnRate);
    } else {
        float t = ((s->c3 * a + s->c2) * a + s->c1) * a + s->c0 + s->bias;
        if (neg) s->body->SetTurn(-t, s->turnRate);
        else s->body->SetTurn(t, s->turnRate);
    }
    fn_80151F18(s->body);
}
