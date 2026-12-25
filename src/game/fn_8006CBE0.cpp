#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92600000,0x92600004=7,0x80404EDC=0x92300000,0x9230015c=0,0x80404F00=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x9230015c=1 PPC_RET=fn_80214620=1 PPC_SEEDSTUB=1
#include "math/vec.h"
#include "game/widget.h"
struct Mat33 {
    F32 m[9];
    Mat33& operator=(const Mat33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Camera;
extern "C" int fn_80214620(void*, int);             // camera mode switch
struct Camera {
    char p0[0x40];
    Vec3f pos;
    Mat33 rot;
    char modes[0x14];
    S32 hasSaved;
    F32 blend, now;
    char p90[4];
    Vec3f pos2;
    Mat33 rot2;
    char pc4[0xe0 - 0xc4];
    void SetMode(int mode)
    {
        if (fn_80214620(modes, mode)) {
            now = 0.0f;
            if (hasSaved) {
                now = blend;
                pos2 = pos;
                rot2 = rot;
            }
        }
    }
};
struct Pointer { char p0[0x108]; F32 f108; char p10c[4]; F32 f110; char p114[0x208 - 0x114]; S32 kind; };
struct Player { char p0[0x21c]; F32 health, maxHealth; char p224[0x5bf8 - 0x224]; GP(Pointer) ptr; };
struct CtlBase { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void Reset(int); };
struct Ctl : CtlBase { char p10[0x198 - 0x10]; };
struct Grab { char p[0x260]; };
struct Aim { char p[0x6c]; };
struct LevelInfo { S32 pad0; S32 world; };
struct Vars {
    S32 first;
    int Pending() const { int r = 1; if (first == 0) r = 0; return r; }
};
struct Level { char pad[0x20]; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" Level lbl_80399440[];
struct Save {
    char p0[0xf0];
    S32 noMusic;
    char pf4[0x15c - 0xf4];
    Vars vars;
    int Coop(int w) const
    {
        int r = 0;
        unsigned fl = lbl_80399440[w].flags;
        if ((fl & 0x10) || (noMusic && (fl & 0x40))) r = 1;
        return r;
    }
};
struct Game {
    char p0[0x54];
    Vec3f pos[2];
    F32 yaw[2];
    char p74[0x3a0 - 0x74];
    GP(LevelInfo) info;
    char p3a4[0x3d0 - 0x3a4];
    S32 views[2];
    char p3d8[4];
    GP(Player) players[2];
    char p3e4[0x2718 - 0x3e4];
    Ctl ctl[2];
    char p2a48[0x2d18 - 0x2a48];
    Grab grab[2];
    char p31d8[0x3528 - 0x31d8];
    Aim aim[2];
    char p3600[0x388c - 0x3600];
    GP(Widget) hud;
};
extern "C" {
extern GP(Game) lbl_80404F64;
extern GP(Save) lbl_80404EDC;               // save data (+0x15c checkpoint record)
extern S32 lbl_80404F00;
extern GP(Camera) lbl_8040572C;             // player cameras
void fn_80054B94(Vars*, Vec3f*, F32*);
int fn_80054FD4(Vars*, const char*);
void fn_80111894(Player*, Vec3f*, float);
int fn_80111714(Player*);
void fn_80115A54(Player*, float);
int fn_80111B00(Player*);
void fn_800FC350(Grab*);
int fn_80104D2C(Aim*);
int fn_8011B9B8(Pointer*, int, int, float);
void fn_80299610(int, int, int);
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline int Split(int w)
{
    int r = 0;
    if ((lbl_80399440[w].flags & 0x20) || (lbl_80399440[w].flags & 0x2000)) r = 1;
    return r;
}
static inline Camera* Cam(int i) { char* c = (char*)(i * sizeof(Camera)); c += (int)lbl_8040572C; return (Camera*)c; }
// Respawn player i: from a pending checkpoint (save +0x15c: restore position/yaw, clear it), or
// otherwise revive in place with at least 75% health (re-enabling the HUD after a death); reset
// the player's controllers, set the camera mode the level type wants, and (unless suppressed)
// restart the level fade/music (skipped for levels whose music keeps playing, unless a hub).
extern "C" void fn_8006CBE0(Game* o, int i)
{
    if (lbl_80404EDC->vars.Pending()) {
        fn_80054B94(&lbl_80404EDC->vars, &o->pos[i], &o->yaw[i]);
        lbl_80404EDC->vars.first = 0;
        fn_80111894(o->players[i], &o->pos[i], o->yaw[i]);
        o->ctl[i].Reset(0);
        fn_800FC350(&o->grab[i]);
        fn_80104D2C(&o->aim[i]);
        Cam(i)->SetMode(10);
    } else {
        if (!fn_80111714(o->players[i])) fn_80111894(o->players[i], &o->pos[i], o->yaw[i]);
        int dead = o->players[i]->health == 0.0f;
        fn_80115A54(o->players[i], Max(o->players[i]->health, o->players[i]->maxHealth * 0.75f));
        if (dead && !(lbl_80399440[o->info->world].flags & 0x80)) lbl_80404F64->hud->SetEnabled(0);
        o->players[i]->ptr->f110 = o->players[i]->ptr->f108 = 1000.0f;
        fn_80111B00(o->players[i]);
        o->ctl[i].Reset(0);
        fn_800FC350(&o->grab[i]);
        switch (o->info->world) {
        case 2: case 8: case 0x15: case 0x26: case 0x27:
            Cam(i)->SetMode(0xf);
            break;
        case 0x19: case 0x1a: case 0x1b:
            Cam(i)->SetMode(0xe);
            break;
        case 0x22:
            fn_8011B9B8(o->players[i]->ptr, 0xb, 0, 1.0f);
            o->players[i]->ptr->kind = 0xb;
            Cam(i)->SetMode(10);
            break;
        case 0x1c:
            Cam(i)->SetMode(0x10);
            break;
        case 0xc: case 0x16: case 0x1e: case 0x1f: case 0x20:
            Cam(i)->SetMode(6);
            break;
        case 0x10: case 0x12: case 0x13:
            Cam(i)->SetMode(10);
            break;
        case 0xf: case 0x11: case 0x1d:
            Cam(i)->SetMode(10);
            break;
        default:
            Cam(i)->SetMode(10);
            break;
        }
        if (lbl_80404F00) return;
        int view = 0;
        if (Split(o->info->world)) view = o->views[i];
        if (!lbl_80404EDC->Coop(o->info->world) || Split(o->info->world)) {
            if (o->info->world == 7) fn_80299610(2, 0, view);
            else fn_80299610(fn_80054FD4(&lbl_80404EDC->vars, "last_fade"), 0, view);
        }
    }
}
