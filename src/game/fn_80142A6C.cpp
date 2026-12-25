#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Cam { char pad[0xc]; VS4(a) virtual int Mode(); };
struct CamMode { char p0[0x160]; F32 dist, height; };
struct CamMgr {
    char p0[0x70]; char set[0x10]; GP(Cam) cur;
    int Mode() { int id; if (!cur) id = 0; else id = cur->Mode(); return id; }
};
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Item { S32 flags; char p4[0xcc]; };
struct ZV : Vec3f { ZV() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Items { char p0[0x1a4]; GP(Item) items; char p1a8[8]; S32 cur; };
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void S11(int); };
struct ObjV : Obj { Vec3f pos; };
struct Drive { char p0[0x40]; F32 top; };
struct Veh { char p0[0x10c]; U32 flags; char p110[0x40c - 0x110]; Drive drive; char p450[0x60c - 0x450]; S32 weapon; };
struct Pl {
    char p0[0x28]; GP(Veh) ride; char p2c[0x44]; Vel vel; char p7c[0x5bc4 - 0x7c]; GP(CamMgr) cam; char p5bc8[0x30];
    GP(Items) inv; char aim[0x3a8]; Vec3f aimVel; char p5fb0[0x10]; S32 aiming; char p5fc4[0x64d8 - 0x5fc4]; GP(ObjV) held;
    void SetAimVel(Vec3f v) { aimVel = v; }
    void Ride(Veh* v) { ride = v; if (v) v->flags |= 0x10000; }
};
struct St { GP(Pl) pl; char p4[0x74]; GP(Veh) next; GP(Veh) veh; char p80[8]; F32 top, dist, height; char p94[0x50]; char gun[4]; };
struct Level { S32 f0, id; };
struct Globs { char p0[0x3a0]; GP(Level) level; };
struct LevelRow { S32 flags; char p4[0x30]; };
struct LevelTable { char p0[0x20]; LevelRow rows[1]; };
extern "C" {
extern GP(Globs) gWorld;               // game globals
extern GP(char) gGame;               // HUD
extern LevelTable gLevels;              // level table (0x34-byte entries, flags at +0x20)
extern char gEvents[];              // message hub
void CGameMgr_ShowHint(char*, int, float, int);       // HUD prompt
void fn_800FE714(void*, int, float, float);
void fn_800FE834(CamMode*, int, float);
void fn_8011BDD8(Items*, int);
Vec3f fn_8011E364(char* src);
void fn_8011E644(char*);
int fn_80144698(St*);
int fn_80145AE4(char*);
void CEventDispatcher_Send(void*, int, void*, void*, void*);     // post a message
CamMode* CameraList_Find(void*, int);
int fn_80250BD4(void*, void*);
}
// Entering the "driving a vehicle" state of a player component (s; *s = player, vehicle s+0x78): the chase camera's
// two distances are saved (s+0x8c, s+0x90) and set for the vehicle, the player is attached to the vehicle and stops,
// the vehicle's top speed (vehicle+0x40c -> +0x40, saved in s+0x88) is raised to at least 1500 and its rider bit
// 0x10000 set; a held item is dropped (item flag 0x20) or its carried object put down (0x40); the HUD prompt 10/11
// (vehicle with or without a weapon, +0x60c) shows outside flag-0x80 levels; message 0x8010a. Returns s+0xe4.
extern "C" char* fn_80142A6C(St* s)
{
    CamMgr* cm = s->pl->cam;
    if (cm->Mode() == 0xa) {
        CamMode* c = CameraList_Find(cm->set, 0xa);
        s->dist = c->dist;
        s->height = c->height;
        fn_800FE714(c, 0, -3.5f, 1.0f);
        fn_800FE834(c, 0, 1.850000023841858f);
    }
    s->veh = s->next;
    fn_80250BD4(s->pl, s->veh);
    fn_80144698(s);
    s->pl->vel.Zero();
    Drive* d = &s->veh->drive;
    float top = d->top;
    s->top = top;
    if (!(top >= 1500.0f)) d->top = 1500.0f;
    fn_80145AE4(s->gun);
    s->pl->Ride(s->veh);
    Items* inv = s->pl->inv;
    if (inv->cur) {
        int fl = inv->items[inv->cur].flags;
        if (fl & 0x20) {
            { Vec3f z(0.0f, 0.0f, 0.0f); s->pl->SetAimVel(z); }
            s->pl->aiming = 0;
            fn_8011E644(s->pl->aim);
        } else if (fl & 0x40) {
            ObjV* h = s->pl->held;
            if (h) {
                Vec3f& d = h->pos; d = fn_8011E364(s->pl->aim);
                s->pl->held->S11(0);
            }
            fn_8011BDD8(s->pl->inv, 0);
        }
    }
    if (!(gLevels.rows[gWorld->level->id].flags & 0x80)) {
        if (s->veh->weapon) CGameMgr_ShowHint(gGame + 0x516c, 0xa, 0.0f, 0);
        else CGameMgr_ShowHint(gGame + 0x516c, 0xb, 0.0f, 0);
    }
    CEventDispatcher_Send(gEvents, 0x8010a, 0, s->pl, 0);
    return s->gun;
}
