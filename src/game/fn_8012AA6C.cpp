#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// event handler bound to a member function
struct Functor { char p[0x10]; };
// input map: for each of the 19 inputs the handlers of the three button events
struct InputMap {
    struct Row { GP(Functor) h[3]; };
    Row row[19];
    S32 count;
    void Set(int input, int event, Functor* f) { row[input].h[event] = f; }
};
struct Meter {
    char p0[0x4c];
    S32 usable;
    char p50[0x1b0 - 0x50];
    S32 mode;
    S32 f1b4;
    S32 state;
    S32 f1bc;
    S32 request;
    int Idle() const { return mode == 0 || mode == 5; }
    int Busy() const { return state != 0; }
};
struct AnimObj {
    char p0[0x80];
    struct Def { char p0[0x104]; U32 flags; };
    GP(Def) def;
};
struct Anim { S16 f0; U16 flags; };
struct Target { char p0[0x4f0]; S32 kind; };
struct Probe {
    char p0[0xc];
    VS4(a) virtual int Kind();
};
struct Rider {
    char p0[0x80];
    GP(Probe) probe;
    int Kind() const { if (!probe) return 0; return probe->Kind(); }
};
struct Place { char p0[0x34]; Vec3f pos; };
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x80 - 0x70];
    GP(Anim) anim;
    char p84[0x1e8 - 0x84];
    S32 f1e8;
    char p1ec[0x228 - 0x1ec];
    S32 f228;
    char p22c[0x36c - 0x22c];
    F32 yaw;
    char p370[0x5ba8 - 0x370];
    S32 f5ba8;
    char p5bac[0x5bc4 - 0x5bac];
    GP(Rider) f5bc4;
    char p5bc8[0x5bf8 - 0x5bc8];
    GP(Meter) meter;
    char p5bfc[0x6364 - 0x5bfc];
    S32 f6364;
    char p6368[0x6374 - 0x6368];
    S32 mode;
    char p6378[0x64dc - 0x6378];
    GP(Target) target;
    char p64e0[0x6750 - 0x64e0];
    GP(Place) grapnel;
    F32 f6754;
    int Take() { int old = f228; f228 = 0; return old; }
};
struct Machine {
    char p0[8];
    Functor on[0x11];
    char p118[0x1fb8 - 0x118];
    struct Ground {
        char p0[0x154];
        GP(AnimObj) obj;
        char p158[0x18c - 0x158];
        S32 valid;
        int Flag() const { if (!valid) return 0; return obj->def->flags & 1; }
    } ground;
    char p2148[0x2824 - 0x2148];
    S32 enabled;
    S32 f2828;
    S32 f282c;
};
struct Comp {
    GP(Player) pl;
    char p4[4];
    InputMap map;
    GP(Machine) sm;
    char pf4[0x110 - 0xf4];
    Functor on[29];
    char p2e0[0x2f4 - 0x2e0];
    Vec3f goal;
    char p300[0x318 - 0x300];
    S32 jumping;
};
struct Hud {
    char pad[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS3(p)
    virtual void PromptOn();
    virtual void PromptOff();
};
struct LevelRow { S32 id; GP(char) dir; char pad8[0x20 - 8]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World {
    char p0[0x3a0];
    GP(Level) level;
    char p3a4[0x388c - 0x3a4];
    GP(Hud) hud;
    char p3890[0x38e0 - 0x3890];
    S32 f38e0;
};
struct Prompt {
    char p0[0x264];
    U8 shown;
    U8 wanted;
};
struct Game {
    char p0[0x15c];
    char stats[0x516c - 0x15c];
    Prompt prompt;
    char p53d2[0x54b8 - 0x53d2];
    S32 f54b8;
};
extern "C" {
extern GP(World) gWorld;
extern GP(Game) gGame;
extern LevelRow gLevels[];
extern U32 lbl_803C5DFC[];
extern U32 kClass_Mover[];
extern char lbl_8034F20C[], lbl_8034BB90[];
extern F32 lbl_80406F68;             // pi
extern F32 lbl_80406F6C;             // 2 pi
extern F32 lbl_80406F88;             // pi / 180
int fn_801234D0(Player*, Vec3f*);
int fn_801169A4(Player*, U32*, int, void*, float, float, int, float);
int fn_80087078(Target*);
int fn_801550A4(Player*);
int CPersistentData_GetInt(void*, const char*);
void PersistentData__SetValue(void*, const char*, const char*, int, int);
int fn_8015C2BC(Player*);
int fn_80141CC4(Player*);
Place* fn_801D5A28(const char*);
void CGameMgr_ShowHint(Prompt*, int, float, int);
int ts_GetCurrentScript(Anim*, int);
int fn_8012F95C(Comp*);
float atan2f(float, float);     // atan2f
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Abs(float a) { return __builtin_fabsf(a); }
// is the wanted prompt on screen?
static inline int Shown(Game* g) { Prompt& p = g->prompt; return g->prompt.wanted && p.shown == g->prompt.wanted; }
static inline int NoAttack() { return (gLevels[gWorld->level->cur].flags >> 8) & 1; }
// Player input map for the frame: picks the context action (slot +0x3c of the table at s+8, HUD prompt id / hint) from
// what is in reach, then the attack / jump / special handler sets by level type and player mode, and the "look" handler.
extern "C" void fn_8012AA6C(Comp* s)
{
    int usePrompt = 0;
    if (s->pl->meter->state >= 9 && s->pl->meter->state <= 12)
        return;
    int hint = 0;
    int hintFlag = 0;
    float hintTime = 0.0f;
    if (s->pl->anim->flags & 1) {
        // input 6 is cleared twice; the compiler drops one of the two, but the register numbers depend on it
        s->map.Set(0, 0, 0);
        s->map.Set(0, 2, 0);
        s->map.Set(0, 1, 0);
        s->map.Set(1, 0, 0);
        s->map.Set(1, 2, 0);
        s->map.Set(1, 1, 0);
        s->map.Set(2, 0, 0);
        s->map.Set(2, 2, 0);
        s->map.Set(2, 1, 0);
        s->map.Set(3, 0, 0);
        s->map.Set(3, 2, 0);
        s->map.Set(3, 1, 0);
        s->map.Set(6, 0, 0);
        s->map.Set(6, 2, 0);
        s->map.Set(6, 1, 0);
        s->map.Set(5, 0, 0);
        s->map.Set(5, 2, 0);
        s->map.Set(5, 1, 0);
        s->map.Set(6, 0, 0);
        s->map.Set(6, 2, 0);
        s->map.Set(6, 1, 0);
        return;
    }
    if (s->pl->f6364 == 0) {
        s->map.Set(6, 0, &s->on[26]);
        s->map.Set(6, 2, &s->on[27]);
        s->map.Set(6, 1, &s->on[28]);
    } else {
        s->map.Set(6, 0, 0);
        s->map.Set(6, 2, 0);
        s->map.Set(6, 1, 0);
    }
    if (s->pl->meter->Idle() && fn_801234D0(s->pl, &s->goal) && s->sm->enabled) {
        s->map.Set(5, 0, &s->on[1]);
    } else if (s->pl->f1e8) {
        s->map.Set(5, 0, &s->sm->on[0x11]);
    } else if (fn_801169A4(s->pl, lbl_803C5DFC, 4, &s->pl->target, 5.0f, lbl_80406F88 * 360.0f, 0, 5.0f)
               && fn_80087078(s->pl->target) && fn_801550A4(s->pl) && !s->pl->Take()) {
        hint = 0x11;
        s->map.Set(5, 0, &s->sm->on[0xd]);
    } else if (gWorld->level->cur == 0xd
               && fn_801169A4(s->pl, lbl_803C5DFC, 6, &s->pl->target, 4.0f, lbl_80406F88 * 90.0f, 0, 1.0f)
               && s->sm->enabled) {
        s->map.Set(5, 0, &s->sm->on[0xf]);
        switch (s->pl->target->kind) {
        default: hint = 0x2e; break;
        case 1: hint = 0x2f; break;
        case 2: hint = 0x30; break;
        case 4: hint = 0x31; break;
        }
    } else if (fn_801169A4(s->pl, lbl_803C5DFC, 7, &s->pl->target, 1.5f, lbl_80406F88 * 90.0f, 0, 1.0f)
               && s->sm->enabled) {
        s->map.Set(5, 0, &s->sm->on[0x10]);
        hint = 0x32;
    } else if (s->pl->meter->Idle()
               && fn_801169A4(s->pl, lbl_803C5DFC, 1, &s->pl->target, 1.5f, lbl_80406F88 * 90.0f, 0, 1.0f)
               && (s->pl->target->kind & s->pl->meter->usable) && s->sm->enabled) {
        if (CPersistentData_GetInt(gGame->stats, lbl_8034F20C) > 0)
            PersistentData__SetValue(gGame->stats, "shrinevisited", lbl_8034BB90, gWorld->level->cur, 1);
        s->pl->meter->request = 4;
        hint = 4;
        s->map.Set(5, 0, &s->sm->on[4]);
    } else if (s->pl->meter->Idle() && fn_8015C2BC(s->pl) && s->sm->enabled) {
        s->map.Set(5, 0, &s->sm->on[0xb]);
        hint = 6;
    } else if (s->pl->meter->Idle() && fn_80141CC4(s->pl) && s->sm->enabled) {
        s->map.Set(5, 0, &s->sm->on[0xa]);
        hint = 5;
        hintTime = 0.75f;
        hintFlag = 1;
    } else if (s->pl->f5ba8) {
        s->map.Set(5, 0, &s->on[25]);
        usePrompt = 1;
    } else if (s->pl->mode == 0) {
        s->map.Set(5, 0, &s->on[5]);
        if (gGame->f54b8 == 0) {
            s->map.Set(6, 0, &s->on[5]);
            s->map.Set(6, 2, 0);
            s->map.Set(6, 1, 0);
        }
    } else
        s->map.Set(5, 0, 0);
    if (s->pl->f5ba8) {
        if (usePrompt)
            gWorld->hud->PromptOn();
        else
            gWorld->hud->PromptOff();
    }
    if (!Shown(gGame)) {
        PORT_TEMP0(GP(AnimObj), near);
        near = 0;
        fn_801169A4(s->pl, kClass_Mover, 0x1a, &near, 4.0f, lbl_80406F88 * 90.0f, 0, 1.0f);
        if (near && (near->def->flags & 0x10))
            hint = 0x33;
    }
    if (gWorld->level->cur == 4 && s->pl->mode == 1) {
        if (!s->pl->grapnel)
            s->pl->grapnel = fn_801D5A28("Grapnel_Post");
        if (s->pl->grapnel) {
            Vec3f d = s->pl->grapnel->pos - s->pl->pos;
            if (LenSq(d) < 576.0f) {
                float rel = WrapPi(s->pl->yaw - Yaw(d));
                if (Abs(rel) < lbl_80406F88 * 10.0f)
                    hint = 0x35;
            }
        }
    }
    CGameMgr_ShowHint(&gGame->prompt, hint, hintTime, hintFlag);
    if (!NoAttack()) {
        if (s->pl->mode == 0) {
            s->map.Set(2, 2, &s->on[9]);
            s->map.Set(2, 0, &s->on[4]);
            s->map.Set(2, 1, &s->on[8]);
            s->map.Set(3, 1, &s->on[10]);
            s->map.Set(3, 2, &s->on[9]);
            s->map.Set(3, 0, &s->on[4]);
        } else if (s->pl->mode == 1) {
            s->map.Set(2, 0, &s->on[13]);
            s->map.Set(3, 0, &s->on[14]);
            s->map.Set(2, 1, &s->on[15]);
            s->map.Set(3, 1, &s->on[12]);
            s->map.Set(2, 2, 0);
            s->map.Set(3, 2, 0);
        }
        if (s->pl->mode == 0) {
            if (s->sm->enabled) {
                if (s->pl->f6754 < 0.25f) {
                    s->map.Set(0, 2, &s->on[7]);
                    s->map.Set(1, 2, &s->on[7]);
                    s->map.Set(0, 0, &s->on[3]);
                    s->map.Set(1, 0, &s->on[3]);
                    s->map.Set(0, 1, 0);
                    s->map.Set(1, 1, 0);
                } else {
                    s->map.Set(0, 1, &s->on[3]);
                    s->map.Set(1, 1, &s->on[3]);
                    s->map.Set(0, 0, 0);
                    s->map.Set(1, 0, 0);
                }
            } else {
                s->map.Set(0, 0, &s->on[6]);
                s->map.Set(0, 1, &s->on[2]);
                s->map.Set(1, 0, &s->on[6]);
                s->map.Set(1, 1, &s->on[2]);
            }
        } else if (s->pl->mode == 1) {
            s->map.Set(0, 0, &s->on[14]);
            s->map.Set(0, 1, &s->on[11]);
            s->map.Set(1, 0, &s->on[14]);
            s->map.Set(1, 1, &s->on[11]);
            s->map.Set(0, 2, 0);
            s->map.Set(1, 2, 0);
        } else
            s->map.Set(0, 0, 0);
    } else if (s->pl->meter->mode == 0xd) {
        s->map.Set(2, 0, &s->on[23]);
        s->map.Set(3, 0, &s->on[23]);
        s->map.Set(0, 0, &s->on[23]);
        s->map.Set(1, 0, &s->on[23]);
    } else {
        s->map.Set(2, 0, 0);
        s->map.Set(3, 0, 0);
        s->map.Set(0, 0, 0);
        s->map.Set(1, 0, 0);
    }
    if (!NoAttack()) {
        if (s->pl->mode == 0 || s->pl->mode == 1) {
            s->map.Set(7, 0, &s->on[24]);
            s->map.Set(8, 0, &s->on[24]);
        } else {
            s->map.Set(7, 0, 0);
            s->map.Set(8, 0, 0);
        }
    }
    S16 anim = ts_GetCurrentScript(s->pl->anim, 1);
    if (s->sm->enabled && LenSq(s->pl->vel) < 0.0001f && !s->jumping && s->pl->f5bc4->Kind() == 0xa
        && s->sm->ground.Flag() && !fn_8012F95C(s) && !s->pl->meter->Busy()
        && s->sm->f282c != gWorld->f38e0 && anim != 0x400)
        s->map.Set(9, 0, &s->sm->on[0xc]);
    else
        s->map.Set(9, 0, 0);
}
