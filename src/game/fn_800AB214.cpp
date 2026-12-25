#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct CamMode { char p0[0xc]; VS4(a) virtual int Mode(); };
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
extern "C" int fn_80214620(void*, int);             // camera mode switch
struct Camera {
    char p0[0x40];
    Vec3f pos;
    Mat33 rot;
    char modes[0x10];
    GP(CamMode) cur;
    S32 hasSaved;
    F32 blend, now;
    char p90[4];
    Vec3f pos2;
    Mat33 rot2;
    int Mode() { int m; if (!cur) m = 0; else m = cur->Mode(); return m; }
    // Switch mode; the current view is kept for blending.
    int SetMode(int mode)
    {
        if (!fn_80214620(modes, mode)) return 0;
        now = blend;
        pos2 = pos;
        rot2 = rot;
        return 1;
    }
};
struct TypeId { U32 value, mask; };
struct ItemDef { S32 kind; };
struct Item { GP(ItemDef) def; };
struct Obj {
    U32 id;
    char p4[0x1fc - 4];
    S32 kind;
    char p200[0x34c - 0x200];
    GP(Item) item;
};
static inline int IsA(Obj* o, const TypeId* t) { return (o->id & t->mask) == t->value; }
struct Tex { S32 v, a, b; };
struct TrigKind { S32 enter, leave, f8, target; Tex t; S32 f1c; };
struct Trigger {
    char p0[0x4ec];
    S32 index;
    F32 delay;
    GP(Obj) toucher;
    Vec3f shotPos;
    Vec3f shotDir;
    F32 shotTime;
    F32 timer;
    S32 savedMode;
    char p51c[0x524 - 0x51c];
    S32 fired;
    S32 hasShot;
    S32 occupied;
    S32 touched;
    char p534[4];
    U32 flags;
    S32 once;
    GP(GP(Obj)) users;                   // null-terminated
    S32 arg;
};
extern "C" {
extern TrigKind lbl_803A0E18[];          // trigger kind table
extern TypeId kClass_Avatar[], kClass_Simple[], kClass_Missile[];
extern char gEvents[];              // message dispatcher
extern GP(Camera) gCameraMgr;          // camera manager
extern GP(char) gWorld;            // game globals
void fn_80066AC8(void*, int);
int fn_800AA44C(Trigger* p);
int fn_800AA484(Trigger*);               // wanted target kind (-1 = any)
Tex* fn_800AA4A0(Trigger*);
void fn_800AB520(Trigger*);
void CEventDispatcher_SendTo(void*, int, Tex*, Trigger*, Obj*);
void fn_80215158(void*, float);          // set blend time
void fn_80217520(void*, Vec3f*);
void fn_80217548(void*, Vec3f*);
}
static inline int Wants(Trigger* s, int kind) { return kind == fn_800AA484(s); }
// Trigger volume touched (s) by object o with contact normal n. The toucher qualifies by kind (flag bits 0x80 /
// 0x100 / 0x4000 of s+0x538 select three object classes, the latter two also filtered by the wanted kind from
// fn_800AA484), then the trigger fires once (s+0x524) unless its cooldown s+0x4f0 runs or (bit 4) the contact is not
// from above. With a camera shot (s+0x528) the camera manager's current mode is saved (s+0x518), the shot camera is
// switched in at s+0x4f8 / s+0x504 and (bit 0x20) a message is posted; otherwise fn_800AB520.
extern "C" void fn_800AB214(Trigger* s, Obj* o, Vec3f* n, int force)
{
    if (s->arg) lbl_803A0E18[s->index].t.v = s->arg;
    int ok = force;
    if ((s->flags & 0x80) && IsA(o, kClass_Avatar)) ok = 1;
    if ((s->flags & 0x100) && IsA(o, kClass_Simple)) {
        if (fn_800AA484(s) == -1 || Wants(s, o->kind)) ok = 1;
    }
    if ((s->flags & 0x4000) && IsA(o, kClass_Missile)) {
        if (fn_800AA484(s) == -1 || Wants(s, o->item->def->kind)) ok = 1;
    }
    if (!ok) return;
    if ((s->flags & 1) && s->fired) return;
    if (s->once && s->fired) return;
    if ((s->flags & 4) && n->y > -0.9f) return;
    if (s->delay > 0.0f) return;
    s->fired = 1;
    s->toucher = o;
    if (s->hasShot) {
        s->savedMode = gCameraMgr->Mode();
        fn_80215158(gCameraMgr, 1.0f);
        gCameraMgr->SetMode(4);
        CamMode* shot = gCameraMgr->cur;
        fn_80217548(shot, &s->shotPos);
        fn_80217520(shot, &s->shotDir);
        fn_80066AC8(gWorld, 0);
        s->delay = 1.0f;
        if (s->flags & 0x20) {
            int id = fn_800AA44C(s);
            CEventDispatcher_SendTo(gEvents, id, fn_800AA4A0(s), s, o);
        }
    } else {
        fn_800AB520(s);
    }
}
