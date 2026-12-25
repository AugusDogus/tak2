#include "port/types.h"
#include "math/vec.h"
struct Powers;
extern "C" void fn_8011BC54(Powers*, int, U32, float);   // end a power
struct Power { F32 time; U32 flags; S32 x; };
struct Powers {                          // the player's power set
    char p0[0x18]; Power slots[33]; char p1a4[0xc]; S32 sel; char p1b4[4]; S32 cur;
    // power `id` is running: selected in one of the two slots or its timer still positive
    int Running(int id) { int r = 0; if (sel == id || cur == id || !(slots[id].time <= 0.0f)) r = 1; return r; }
    void Use(int id, float amount) { fn_8011BC54(this, id, 0, amount); }
    void UseUp(int id) { fn_8011BC54(this, id, 0, slots[id].time); }
};
struct ObjectBase {
    char p0[0x30];                       // vtable pointer at +0x30
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5();
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10();
    virtual void Hide(int on);           // slot 11
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16();
    virtual void Moved();                // slot 17
    virtual void a18(); virtual void a19();
    virtual void Place();                // slot 20
};
struct Object : ObjectBase {
    Vec3f pos;                           // +0x34
    void SetPos(const Vec3f& p) { pos = p; Moved(); Place(); }
};
struct Level { S32 f0, id; };
struct Game { char p0[0x3a0]; GP(Level) level; int World() const { return level->id; } };
struct Player : Object {
    char p40[0x32c - 0x40]; S32 state; char p330[0x5bf8 - 0x330];
    GP(Powers) powers; char p5bfc[0x60b4 - 0x5bfc]; S32 f60b4; char p60b8[0x60fc - 0x60b8];
    S32 slot; char p6100[4]; U32 fx; S32 sound; char p610c[0x6190 - 0x610c];
    Vec3f spots[20]; F32 headings[20]; S32 used[20];     // remembered safe spots
    char p6320[0x64d8 - 0x6320]; GP(Object) carried; char p64dc[0x20]; Vec3f carriedPos; char p6508[0x6534 - 0x6508];
    F32 stretch, stretchTo, stretchV;    // +0x6534
};
extern "C" {
extern GP(Game) gWorld;
extern GP(char) gConsole;            // log
extern char gEvents[];              // message hub
char* fn_80066874(void);
void fn_8006CBE0(char*, int);
void fn_8010F2C8(Player*, float, float, float, Vec3f*);
void fn_80111158(Player*, int);
void fn_80111894(Player*, Vec3f*, float);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // start player animation
void fn_8011BDD8(Powers*, int);
void SfxLoop_Stop(S32*);
void CmdCon__PrintNotify(void*, const char*, ...);
void fn_801CA8D4(char*, int, void*, Player*);
void fn_8028741C(U32, int);
int fn_80287730(U32);                    // handle -> object
int Emitter__Deactivate(int);
}
// Player dies / is taken out (state 12): end the running juju powers, drop the attached effect and the carried
// object, stop the loop sound, tell the game (message 0xc0039 with the player index when `notify`), and reset the
// scale factors.
extern "C" void fn_80110C5C(Player* p, int notify)
{
    PORT_TEMP0(S32, idx);
    idx = p->slot;
    if (p->powers->Running(9)) { fn_8011BC54(p->powers, 9, 0, 1.0f); CAvatar_StartAnimation(p, 0x100, 1, 1, 0, 1); }
    if (p->powers->Running(12)) { fn_8011BC54(p->powers, 12, 0, 1.0f); CAvatar_StartAnimation(p, 0x100, 1, 1, 0, 1); }
    if (p->powers->Running(11)) { fn_8011BC54(p->powers, 11, 0, 1.0f); CAvatar_StartAnimation(p, 0x100, 1, 1, 0, 1); }
    if (p->powers->Running(10)) { fn_8011BC54(p->powers, 10, 0, 1.0f); CAvatar_StartAnimation(p, 0x100, 1, 1, 0, 1); }
    if (p->powers->Running(14)) { fn_8011BC54(p->powers, 14, 0, 1.0f); CAvatar_StartAnimation(p, 0x100, 1, 1, 0, 1); }
    if (p->powers->Running(29)) p->powers->UseUp(29);
    if (p->fx) {
        Emitter__Deactivate(fn_80287730(p->fx));
        fn_8028741C(p->fx, 0);
    }
    Object* c = p->carried;
    if (c) {
        c->Hide(0);
        fn_8011BDD8(p->powers, 0);
        c->SetPos(p->carriedPos);
    }
    if (p->f60b4 != 12) fn_80111158(p, 0);
    if (p->sound) {
        SfxLoop_Stop(&p->sound);
        p->sound = 0;
    }
    if (notify) fn_801CA8D4(gEvents, 0xc0039, &idx, p);
    fn_8006CBE0(fn_80066874(), p->slot);
    if (p->used[0] == 1) {
        CmdCon__PrintNotify(gConsole, "Fall To Death - SpawnActive TRUE");
        fn_80111894(p, &p->spots[0], p->headings[0]);
    }
    p->state = 12;
    p->stretch = 1.0f;
    p->stretchTo = 1.0f;
    p->stretchV = 0.0f;
    if (gWorld->level->id == 0x14) fn_8010F2C8(p, -1.0f, 0.0f, 0.0f, &p->pos);
}
