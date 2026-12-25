// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000700,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000701,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000303,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=1,0x921001dc=0,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=1,0x921001dc=2,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=1,0x92002838=0x3f000000 PPC_RET=fn_8011A730=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=0,0x92002838=0x3f800000 PPC_RET=fn_8011A730=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=0,0x92002838=0x40000000 PPC_RET=fn_8011A730=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
struct Anim { char p0[0xa]; S16 id; };
struct Model { char p0[0xf0]; GP(Anim) anim; };
struct Player {
    char p0[0x64]; Vec3f vel; char p70[0x80 - 0x70]; GP(Model) model; char p84[0x1dc - 0x84]; U32 flags;
    char p1e0[0x210 - 0x1e0]; S32 state; char p214[0x2e0 - 0x214]; F32 cost1, cost2; char p2e8[0x5bf8 - 0x2e8]; GP(char) meter;
    int Anim() const { return model->anim->id; }
};
struct JumpTable { char p0[0x24]; F32 second; };
struct State {
    GP(Player) pl; char p4[0x128 - 4]; GP(JumpTable) table; char p12c[0x2800 - 0x12c];
    F32 f2800, f2804; char p2808[4]; S32 airborne; S32 swinging; char p2814[0x2824 - 0x2814];
    S32 want; char p2828[4]; S32 surface; F32 f2830; char p2834[4]; F32 slope; char p283c[0x28c8 - 0x283c];
    S32 c8, cc; char p28d0[0x28e8 - 0x28d0]; F32 upSpeed;
};
extern "C" {
void fn_8011507C(Player*, int, int);     // store the step
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8013C2A4(State*, int);
float fn_80140EC8(GP(JumpTable)*, int);
void fn_80140F9C(GP(JumpTable)*, int, F32*, F32*);
float fn_80182684(char*, int);
}
// Start a jump of a player ability block (s; *s = player) unless the player's state +0x210 is above 2: the
// vertical speed comes from the jump table (+0x128, kind +0x282c), boosted by 1.43 during animations 0x700/0x701/
// 0x303 or (second jump with flag 2 of +0x1dc) and replaced by the table's +0x24 for a plain second jump, which
// costs +0x2e4 of the power meter (a first jump costs +0x2e0). When sqrt(1 - c^2) is negligible against c = +0x2838
// (capped at 1) only the step is cleared; otherwise the speed is applied (+0x68), the step stored, and the jump state initialised.
extern "C" void fn_80138C9C(State* s)
{
    if (s->pl->state <= 2) {
        s->pl->vel.y = s->upSpeed;
        s->swinging = 0;
        s->f2800 = 0.0f;
        float cost = 0.0f;
        int anim = s->pl->model->anim->id;
        float jv = fn_80140EC8(&s->table, s->surface);
        if (anim == 0x700 || anim == 0x701 || anim == 0x303) {
            jv *= 1.43f;
        } else if (!s->want && s->airborne) {
            if (!(s->pl->flags & 2)) {
                cost = s->pl->cost2;
                jv = s->table->second;
            } else {
                jv *= 1.43f;
            }
        } else {
            cost = s->pl->cost1;
        }
        if (fn_8011A730(s->pl->meter)) {
            if (!(fn_80182684(s->pl->meter, 0x14) < cost))
                fn_8011B0F8(s->pl->meter, cost, 0);
        }
        float c = s->slope;
        if (!(c <= 1.0f)) c = 1.0f;
        float r = fn_8018CF54(1.0f - c * c);
        if (IsZero(c, r)) {
            fn_8011507C(s->pl, 0, 0);
            return;
        }
        PORT_TEMP0(F32, a);
        PORT_TEMP0(F32, b);
        fn_80140F9C(&s->table, s->surface, &a, &b);
        s->pl->vel.y = jv;
        fn_8011507C(s->pl, 1, 0);
        fn_8013C2A4(s, 0);
        s->want = 0;
        s->f2830 = 0.0f;
        s->c8 = 1;
        s->cc = 1;
    } else {
        fn_8011507C(s->pl, 0, 0);
    }
    s->f2804 = 0.0f;
}
