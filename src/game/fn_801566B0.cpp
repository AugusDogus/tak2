#include "port/types.h"
#include "math/vec.h"
struct Probe { char pad[4]; virtual void Set(S32* v); virtual void Get(F32* out); };
struct Player {
    char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char p70[0x370]; GP(Probe) ground; char p3e4[0x18]; GP(Probe) rate;
};
extern "C" {
extern F32 lbl_80406F70;                 // pi / 2
int fn_80054618(char*, int, int);
void fn_8010F194(Player*, void*);
char* fn_8010F250(Player* p);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
char* ParticleEmitter_Create(const char* name, Vec3f* pos, Vec3f*, int, int, int, int, int, int);
}
struct Vehicle {
    char p0[0x6b8];
    S32 f6b8;
    F32 f6bc, f6c0;
    void SetSteer(float v, float e)
    {
        f6b8 = 1;
        if (!(v >= -lbl_80406F70)) f6bc = -lbl_80406F70;
        else if (!(v <= lbl_80406F70)) f6bc = lbl_80406F70;
        else f6bc = v;
        f6c0 = e;
    }
};
struct Glide {
    GP(Player) pl;
    char p4[4];
    char timers[0xe8];
    GP(Vehicle) veh;
    char pf4[0x30];
    F32 rate, f128;
    S32 f12c, f130;
    GP(char) effect;
    char p138[0xc];
    F32 hi;
    char p148[4];
    F32 lo;
};
// Start of a glide-like player state (s; owner at +0, state block at +0xf0): attaches the effect to
// the owner (+0x134), clears a prompt, zeroes +0x128, samples the pad option (+0x12c), derives the
// starting rate +0x124 from the owner's probe +0x3fc (interpolating +0x14c .. +0x144), links the state data,
// sets the two prompts, starts move 0x100, enables the owner's probe +0x3e0 and resets the block's turn
// (+0x6b8 = 1, +0x6bc = 0 clamped to +-lbl_80406F70, +0x6c0 = 0) and +0x130.
extern "C" void fn_801566B0(Glide* s)
{
    s->effect = ParticleEmitter_Create("Suit_Displacement", &s->pl->pos, &s->pl->vel, 0, 0, 0, 0, 0, -1);
    CActor_SetAnimScriptVarInt(s->pl, "chickenFlap", 0, 0);
    s->f128 = 0.0f;
    s->f12c = fn_80054618(fn_8010F250(s->pl), 0, 0);
    F32 v;
    s->pl->rate->Get(&v);
    s->rate = v * (s->hi - s->lo) + s->lo;
    fn_8010F194(s->pl, s->timers);
    CActor_SetAnimScriptVarInt(s->pl, "underControl", 1, 0);
    CActor_SetAnimScriptVarInt(s->pl, "onGround", 0, 0);
    CAvatar_StartAnimation(s->pl, 0x100, 1, 1, 0, 1);
    S32 on = 1;
    s->pl->ground->Set(&on);
    s->veh->SetSteer(0.0f, 0.0f);
    s->f130 = 0;
}
