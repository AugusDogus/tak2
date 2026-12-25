// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000
#include "port/types.h"
struct Player { char pad0[0x22c]; char vars[4]; };   // tuning variable table at +0x22c
struct Functor { GP(char) vt; S32 owner; S32 fn[2]; };
struct EventMap {
    GP(Functor) on[19][3];
    GP(Functor) stick;                   // +0xe4
    void Set(int event, int i, Functor* f) { on[event][i] = f; }
};
struct State {
    GP(Player) player;
    GP(char) vt;
    EventMap map;                        // +0x08
    S32 owner;                           // +0xf0
    Functor onA, onB, onC, onD;          // +0xf4
    F32 maxPitchRate, pitchTime, maxTurnRate, time, thrust, horizTime, turnTime;   // +0x134
    F32 bottomSpeed, cushion;            // +0x150
    F32 maxAscent, maxDescent, neutralPitch;                                       // +0x158
    F32 breakPitch, breakSpeed, peakPitch, peakSpeed;                              // +0x164
};
extern "C" void fn_8011D1C4(char* tbl, F32* slot, const char* name, float def, float lo, float hi, int flag);
#define Reg(m, name, def, lo, hi, flag) fn_8011D1C4(s->player->vars, &s->m, name, def, lo, hi, flag)
// Fan updraft flight state setup (its curves are validated by fn_8017B8B4): internal pointers / cleared links and its 16
// tuning variables (name, default, range) registered in the player's variable table (player + 0x22c).
extern "C" void fn_8017B578(State* s)
{
    EventMap& m = s->map;
    m.Set(0, 0, &s->onD);
    m.Set(1, 0, &s->onD);
    m.Set(0, 1, 0);
    m.Set(1, 1, 0);
    m.Set(0, 2, 0);
    m.Set(1, 2, 0);
    m.Set(4, 0, &s->onB);
    m.Set(4, 1, &s->onC);
    m.stick = &s->onA;
    Reg(maxAscent, "FanUpdraftMaxAscent", 5.0f, 0.0f, 20.0f, 1);
    Reg(maxDescent, "FanUpdraftMaxDescent", -6.0f, -20.0f, 0.0f, 1);
    Reg(neutralPitch, "FanUpdraftNeutralPitch", 0.785f, 0.0f, 1.57f, 1);
    Reg(breakPitch, "FanUpdraftBreakpointHorizPitch", 0.393f, 0.0f, 1.57f, 1);
    Reg(breakSpeed, "FanUpdraftBreakpointHorizSpeed", 0.5f, 0.0f, 20.0f, 1);
    Reg(peakPitch, "FanUpdraftPeakHorizPitch", 0.785f, 0.0f, 1.57f, 1);
    Reg(peakSpeed, "FanUpdraftPeakHorizSpeed", 5.0f, 0.0f, 20.0f, 1);
    Reg(maxPitchRate, "FanUpdraftMaxPitchRate", 6.0f, 0.0f, 10.0f, 0);
    Reg(pitchTime, "FanUpdraftPitchTimeConstant", 0.05f, 0.0f, 1.0f, 0);
    Reg(maxTurnRate, "FanUpdraftMaxTurnRate", 6.0f, 0.0f, 10.0f, 0);
    Reg(time, "FanUpdraftTimeConstant", 0.2f, 0.0f, 2.0f, 0);
    Reg(thrust, "FanUpdraftForwardThrust", 20.0f, 0.0f, 100.0f, 0);
    Reg(horizTime, "FanUpdraftHorizontalTimeConstant", 1.0f, 0.0f, 2.0f, 0);
    Reg(turnTime, "FanUpdraftTurnTimeConstant", 0.0f, 0.0f, 2.0f, 0);
    Reg(bottomSpeed, "FanUpdraftBottomSpeed", 0.5f, 0.0f, 5.0f, 1);
    Reg(cushion, "FanUpdraftCushionHeight", 0.75f, 0.1f, 5.0f, 1);
}
