#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Bit-flag value type (user copy constructor, so results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator~() const { Flags r(*this); r.v = ~r.v; return r; }
    Flags& operator&=(const Flags& o) { v &= o.v; return *this; }
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Quat { F32 x, y, z, w; };
struct Shape {
    VS8(a) VS8(b) VS4(c)
    virtual void Get(F32* mass, Mtx33* rot, Vec3f* scale, Mtx33* m, Vec3f* vel, Quat* spin);
    virtual void Set(Vec3f* vel, Quat* spin);
};
struct Mount { char p0[0x64]; Vec3f vel; char p70[0x508]; S32 rider; };
struct Carrier { char p0[0x190]; Shape shape; Shape* Body() { return &shape; }  char p194[0x2a28]; S32 rider; };
struct Actor { char p0[0x10]; Flags flags; void Clear(const Flags& f) { flags &= ~f; } };
struct Handle { char p0[0x538]; GP(Actor) ridden; };
struct CamMgr { char p0[0x70]; char list[0x14]; S32 on; char p88[0x58]; };   // 0xe0 bytes per player
struct World { char p0[0x70]; char list[1]; };
struct Player { char p0[0x28]; S32 riding; char p2c[0x5b98]; GP(CamMgr) cams; char p5bc8[0x534]; S32 slot; };
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(Handle) handle;
    char pf4[0x88];
    F32 cam0, cam1, cam2;
};
extern "C" {
extern char gEvents[];              // message hub
extern GP(CamMgr) gCameraMgr;          // camera manager
extern Flags lbl_80405BFC;               // "being ridden" flag bit
void fn_800E3D24(Carrier*, int);
void fn_800FE714(char*, int, float, float);
void fn_800FE834(char*, int, float);
void fn_800FE91C(char*, int, float);
void fn_8010F520(Player*, Mount*);
void fn_80119770(Player* p, int b);
int fn_8012A15C(Handle*, char*);        // attach to a mount (0 = none)
int fn_8012A234(Handle*);                // riding a mount object
int fn_8012A23C(Handle*);                // riding a carrier
Mount* CAvatar_GetMount(Handle*);             // the mount
Carrier* fn_8012A260(Handle* h);         // the carrier
char* fn_8012A2F0(Handle*);
void CEventDispatcher_Send(void*, int, void*, void*, void*);     // post a message
char* CameraList_Find(char*, int);
int fn_80250BD4(Player*, int);
}
// Dismount of the player's ride component (s; *s = player, ride handle s+0xf0): message 0x20013; an upward velocity
// of the mount (or of the carrier's shape, through its virtual slots 20 / 21) is cancelled; leaving a carrier also
// restores the player's camera (slot flag, the three saved camera values s+0x17c..s+0x184); the mount / carrier
// forgets its rider, the ridden object's flag bit lbl_80405BFC is cleared and the player is detached.
extern "C" void fn_80121568(Ride* s)
{
    CEventDispatcher_Send(gEvents, 0x20013, 0, s, fn_8012A2F0(s->handle));
    Vec3f v;
    if (fn_8012A234(s->handle)) {
        v = CAvatar_GetMount(s->handle)->vel;
        Vec3f& r = v;
        if (!(r.y <= 0.0f)) {
            r.y = 0.0f;
            CAvatar_GetMount(s->handle)->vel = v;
        }
    } else if (fn_8012A23C(s->handle)) {
        fn_80119770(s->pl, 1);
        Mtx33 rot;
        Vec3f scale;
        Mtx33 m;
        Vec3f vel;
        Quat spin;
        F32 mass;
        fn_8012A260(s->handle)->Body()->Get(&mass, &rot, &scale, &m, &vel, &spin);
        if (!(vel.y <= 0.0f)) {
            SetY(vel, 0.0f);
            fn_8012A260(s->handle)->Body()->Set(&vel, &spin);
        }
        CameraList_Find(gCameraMgr->list, 0xa);
        gCameraMgr[s->pl->slot].on = 1;
        char* cam = CameraList_Find(s->pl->cams->list, 0xa);
        fn_800FE714(cam, 0, s->cam0, 3.39e38f);
        fn_800FE834(cam, 0, s->cam1);
        fn_800FE91C(cam, 0, s->cam2);
    }
    Mount* mount = 0;
    if (fn_8012A234(s->handle)) mount = CAvatar_GetMount(s->handle);
    fn_8010F520(s->pl, mount);
    if (fn_8012A234(s->handle)) {
        CAvatar_GetMount(s->handle)->rider = 0;
    } else if (fn_8012A23C(s->handle)) {
        fn_8012A260(s->handle)->rider = 0;
        fn_800E3D24(fn_8012A260(s->handle), -1);
    }
    s->handle->ridden->Clear(lbl_80405BFC);
    int none = 0;
    fn_8012A15C(s->handle, 0);
    fn_80250BD4(s->pl, 0);
    s->pl->riding = none;
}
