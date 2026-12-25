// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct Kart;
extern "C" {
extern char lbl_803C5D8C[];              // class id
extern char lbl_80367808[], lbl_803677E8[], lbl_80367718[], lbl_803678C8[];   // vtables of this class
extern char lbl_803D5340[];              // message hub
extern GP(char) lbl_8040594C;
void* fn_80086240(void* v, char* owner);         // inventory constructor
int fn_800E1F78(Kart* o, int unused, int cfg, int owner, Vec3f* pos, float yaw, char* rider);
void* fn_800E84FC(void*);
void* fn_80184254(void*);                 // wheel constructor
void* fn_801AEEB4(void*, void*);          // base constructor
void* fn_801CA3F4(void*);
void fn_801CA53C(char*, void*, int);     // listen for messages
void* fn_801FCE74(void* p);
char* fn_802E8268(char* a, char* b, Vec3f* pos, Mtx33* rot, int c, int d, int e, float x, float f2, float f3, float f4,
                  float f5, float f6);
int fn_802E8454(char*, char*, float);
}
struct Actor {                           // base object with a second vtable at +0x190
    char p0[0x30];
    GP(char) vt;                         // 0x30
    Vec3f pos;                           // 0x34
    Mtx33 rot;                           // 0x40
    char p64[0x190 - 0x64];
    GP(char) vtActor;                    // 0x190
    char p194[0x348 - 0x194];
    Actor(char* cls) { fn_801AEEB4(this, cls); }
};
struct Listener { char p0[0x18]; GP(char) vt; Listener() { fn_801CA3F4(this); } };
struct Path { char p0[0xa0]; GP(char) vt; Path() { fn_801FCE74(this); } };
struct Shared { char p0[0x130]; F32 radius; char p134[0x188 - 0x134]; Shared() { fn_800E84FC(this); } };
struct View { char p0[0x48]; GP(Kart) owner; char p4c[0x8a8 - 0x4c]; void SetOwner(Kart* k) { owner = k; } };
struct Wheel { S32 f0; View view; Wheel() { fn_80184254(this); } };
struct Axle { char p0[8]; Wheel wheel[2]; };
struct Contact { char p0[0x3c]; Contact() {} };
struct Inventory { GP(char) owner; GP(char) items[0x6a]; S32 cur; Inventory(char* o) { fn_80086240(this, o); } };
struct Bases : Actor, Listener, Path {
    Bases(char* cls) : Actor(cls) {
        vtActor = lbl_80367808;
        Listener::vt = lbl_803677E8;
        Path::vt = lbl_80367718;
        Actor::vt = lbl_803678C8;
    }
};
struct Timer { S32 f0, f4; Timer() { f4 = 0; } };
struct Kart : Bases {
    Listener* GetListener() { return this; }
    void SetShadow(char* s) { shadow = s; fn_802E8454(lbl_8040594C, shadow, 0.8f); }
    char p408[0x434 - 0x408];
    S32 f434;
    Shared shared;                       // 0x438
    Axle axle[2];                        // 0x5c0
    Contact contact[2];                  // 0x2880
    S32 f28f8;
    char p28fc[0x2908 - 0x28fc];
    Inventory inv;                       // 0x2908
    char p2ab8[0x2acc - 0x2ab8];
    GP(char) shadow;                     // 0x2acc
    char p2ad0[0x2adc - 0x2ad0];
    S32 player;                          // 0x2adc
    F32 f2ae0;
    char p2ae4[0x2b40 - 0x2ae4];
    S32 f2b40;
    char p2b44[0x2b74 - 0x2b44];
    Timer timer;                         // 0x2b74
    char p2b7c[0x2bbc - 0x2b7c];
    S32 f2bbc;
    Kart(int a2, int cfg, int owner, char* h1, char* h2, char* rider, Vec3f* start, float yaw, S32 pl)
        : Bases(lbl_803C5D8C), inv(0)
    {
    }
};
// Constructor of a vehicle-like object (o): base part, listener (+0x348), +0x364, vtables, +0x438, the 2 x 2
// wheels (0x8ac bytes each from +0x5c8, pairs 0x1160 apart) with their back pointers, an inventory (+0x2908) and
// cleared state; it is then set up (fn_800E1F78), gets a shadow/ground helper (+0x2acc, registered with scale
// 0.8) and starts listening for messages of class 0x20000. Returns o.
extern "C" Kart* fn_800E1B18(Kart* o, int a2, int cfg, int owner, char* h1, char* h2, char* rider, Vec3f* start, float yaw,
                             S32 player)
{
    new (o) Kart(a2, cfg, owner, h1, h2, rider, start, yaw, player);
    o->player = player;
    o->f434 = 0;
    o->f28f8 = 0;
    o->f2bbc = 0;
    o->f2b40 = 0;
    for (int a = 0; a <= 1; a++)
        for (int b = 0; b < 2; b++) o->axle[a].wheel[b].view.SetOwner(o);
    fn_800E1F78(o, a2, cfg, owner, start, yaw, rider);
    o->shadow = fn_802E8268(h1, h2, &o->pos, &o->rot, 0, 0, 0, o->shared.radius, 1.0f, 10.0f, 25.0f, 0.5f, 0.05f);
    fn_802E8454(lbl_8040594C, o->shadow, 0.8f);
    fn_801CA53C(lbl_803D5340, o->GetListener(), 0x20000);
    o->f2ae0 = 1.0f;
    return o;
}
