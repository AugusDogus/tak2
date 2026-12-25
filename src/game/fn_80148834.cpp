#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern U32 lbl_80405708 asm("lbl_80405708");
struct Rider { char p0[0x10c]; U32 flags; };
struct Actor { VS5(a) virtual Rider* Body(); };
struct ObjV {
    char p0[0x28];
    GP(Rider) body;
    char p2c[4];
    VS8(a) VS3(b)
    virtual void Hide(int);              // slot 11
    VS5(d)
    virtual void Moved();                // slot 17
    VS2(e)
    virtual void Released();             // slot 20
};
struct Obj : ObjV {
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;
    char p70[0x374 - 0x70];
    GP(Actor) carrier;
    GP(Rider) rider;
    char p37c[0x63c - 0x37c];
    S32 special;
    void SetCarrier(Actor* a) {
        carrier = a;
        if (a) {
            body = a->Body();
            Rider* r = carrier->Body();
            U32 m = lbl_80405708;
            rider = r;
            if (m) r->flags |= m;
        } else {
            body = 0;
            rider = 0;
        }
    }
};
struct Item { S32 flags; char p4[0xcc]; };
struct Items {
    char p0[0x1a4]; GP(Item) items; char p1a8[8]; S32 cur;
    int Flags() { return items[cur].flags; }
};
struct Player {
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    char p64[0x34];
    GP(Actor) actor;
    char p9c[0x5bf8 - 0x9c];
    GP(Items) inv;
    char aim[0x3a8];
    Vec3f aimVel;
    char p5fb0[0x10];
    S32 aiming;
    char p5fc4[0x64d8 - 0x5fc4];
    GP(Obj) held;
    void SetAimVel(Vec3f v) { aimVel = v; }
};
struct State { GP(Player) o; char p4[0xf8]; S32 on; };
struct Session { char p0[0x516c]; char prompt[4]; };
extern "C" {
extern GP(Session) gGame;
int fn_801150AC(Player*, int);           // script argument as an int
void fn_8011C600(Items*);
void CGameMgr_ShowHint(char*, int, float, int); // HUD prompt
Vec3f fn_8011E364(char* aim);            // hand position
void fn_8011BDD8(Items*, int);            // end the item mode
void fn_8011E644(char*);
int fn_8009B7D4(int);                    // object kind of an item
Obj* fn_80099AD4(void*, int, Vec3f*, int);   // constructor
void fn_8009A874(Obj*, int);
void CActor_MarkForDeath(Obj*, float);
void* Heap_New(int);                  // new
}
enum HandStep { STEP_BEGIN, STEP_HOLD, STEP_CANCEL, STEP_PUT, STEP_END };
// Scripted item step of a player component: with a carried object it is dropped, held on, put away (item flags 0x20 /
// 0x40) or placed at the hand; without one, a carrying item (flag 4) first creates the object.
extern "C" void PickupObject_80148834(State* s, int arg)
{
    unsigned step = fn_801150AC(s->o, arg);
    Obj* h = s->o->held;
    if (h) {
        switch (step) {
        case STEP_BEGIN:
            h->Hide(0);
            s->o->held->Moved();
            s->o->held->Released();
            fn_8011BDD8(s->o->inv, 0);
            break;
        case STEP_HOLD:
            fn_8011C600(s->o->inv);
            break;
        case STEP_CANCEL: {
            CGameMgr_ShowHint(gGame->prompt, 0, 0.0f, 0);
            int fl = s->o->inv->Flags();
            if (fl & 0x20) {
                { Vec3f z(0.0f, 0.0f, 0.0f); s->o->SetAimVel(z); }
                s->o->aiming = 0;
                fn_8011E644(s->o->aim);
            } else if (fl & 0x40) {
                Vec3f& pos = s->o->held->pos;
                pos = fn_8011E364(s->o->aim);
                s->o->held->Hide(0);
                fn_8011BDD8(s->o->inv, 0);
            }
            break;
        }
        case STEP_PUT: {
            CGameMgr_ShowHint(gGame->prompt, 0, 0.0f, 0);
            int fl = s->o->inv->Flags();
            if (fl & 4) {
                Obj* o = s->o->held;
                Vec3f off(-0.2f, 0.0f, 0.3f);
                Vec3f p = fn_8011E364(s->o->aim) + off * s->o->rot;
                fn_8011BDD8(s->o->inv, 0);
                o->pos = p;
                o->vel.x = 0.0f;
                o->vel.z = 0.0f;
                o->Moved();
                o->Released();
                o->SetCarrier(s->o->actor);
            } else if (fl & 0x20) {
                CActor_MarkForDeath(s->o->held, 0.0f);
                fn_8011BDD8(s->o->inv, 1);
            }
            break;
        }
        case STEP_END:
            break;
        }
    } else {
        switch (step) {
        case STEP_BEGIN:
            if (s->o->inv->Flags() & 4) {
                PORT_TEMP(Vec3f, p)(fn_8011E364(s->o->aim));
                Obj* o = fn_80099AD4(Heap_New(0x648), fn_8009B7D4(s->o->inv->cur), &p, -2);
                fn_8009A874(o, 0);
                if (s->o->inv->Flags() & 0x4000) o->special = 1;
                s->o->held = o;
                fn_8011BDD8(s->o->inv, 0);
            }
            break;
        case STEP_HOLD:
            break;
        case STEP_CANCEL: {
            CGameMgr_ShowHint(gGame->prompt, 0, 0.0f, 0);
            int fl = s->o->inv->Flags();
            if (fl & 0x20) {
                { Vec3f z(0.0f, 0.0f, 0.0f); s->o->SetAimVel(z); }
                s->o->aiming = 0;
                fn_8011E644(s->o->aim);
            } else if (fl & 0x40) {
                fn_8011BDD8(s->o->inv, 0);
            }
            break;
        }
        case STEP_PUT: {
            CGameMgr_ShowHint(gGame->prompt, 0, 0.0f, 0);
            int fl = s->o->inv->Flags();
            if (fl & 4) {
                PORT_TEMP(Vec3f, p)(fn_8011E364(s->o->aim));
                Obj* o = fn_80099AD4(Heap_New(0x648), fn_8009B7D4(s->o->inv->cur), &p, -2);
                p.Set(0.0f, 0.0f, -0.2f);
                Vec3f q = fn_8011E364(s->o->aim) + p * s->o->rot;
                fn_8011BDD8(s->o->inv, 0);
                o->pos = q;
                o->vel.x = 0.0f;
                o->vel.z = 0.0f;
                o->Moved();
                o->Released();
                o->SetCarrier(s->o->actor);
            } else if (fl & 0x20) {
                fn_8011BDD8(s->o->inv, 1);
            }
            break;
        }
        case STEP_END:
            CGameMgr_ShowHint(gGame->prompt, 0, 0.0f, 0);
            fn_8011BDD8(s->o->inv, 0);
            break;
        }
    }
    s->on = 1;
}
