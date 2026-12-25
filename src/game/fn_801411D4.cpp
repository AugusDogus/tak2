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
struct Ob {
    char p0[0x34]; Vec3f pos; char p40[0x24]; Vel vel; char p70[0x128 - 0x70]; S32 f128; char p12c[0x194 - 0x12c];
    char brain[0x360]; S32 carried; char p4f8[4]; S32 f4fc;
};
struct Pl {
    char p0[0x34]; Vec3f pos; char p40[0x36c - 0x40]; F32 yaw; char p370[0x5bc4 - 0x370]; GP(CamMgr) cam;
    char p5bc8[0x6364 - 0x5bc8]; GP(Ob) held;
};
struct Body { char p0[0x128]; char t[0x74]; char a19c[0x3cc]; char a568[4]; };
struct St { GP(Pl) pl; char p4[4]; char link[0xe8]; GP(Body) body; char pf4[0x3c]; S32 saved; U32 flags; F32 dist; S32 emitter; };
extern "C" {
extern const S32 lbl_8040706C;
extern F32 lbl_80406F8C;                 // radians to degrees
extern char gEvents[];              // message hub
void fn_800FE714(void*, int, float, float);
void fn_8010F194(void*, void*);
int CAvatar_StartAnimation(Pl*, int, int, int, int, int);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);   // direction of a heading in degrees
void CEventDispatcher_Send(void*, int, void*, void*, void*);   // post a message
void fn_801E2328(Ob*, Vec3f*);
void fn_801E3D78(Ob*, int);
CamMode* CameraList_Find(void*, int);           // camera mode object by id
}
// Start of the carry state (s; owner at +0, carried object at owner +0x6364, body at +0xf0): saves the object's
// +0x128 in +0x130 and replaces it, marks it carried (+0x4f4), links the state data, plays sound 0x1800, posts
// message 0x20019 with the owner and the object's brain (+0x194), places the object 0.75 ahead of the owner along
// its heading (+0x36c), zeroes the object's velocity (+0x64), sets flag 2 of +0x134, attaches the two hand
// anchors and, in camera mode 0xa, remembers that mode's +0x160 in +0x138 and retunes it.
extern "C" void fn_801411D4(St* s)
{
    s->emitter = 0;
    s->saved = s->pl->held->f128;
    s->pl->held->f128 = lbl_8040706C;
    s->pl->held->carried = 1;
    fn_8010F194(s->pl, s->link);
    CAvatar_StartAnimation(s->pl, 0x1800, 0, 0, 0, 1);
    CEventDispatcher_Send(gEvents, 0x20019, 0, s->pl, s->pl->held ? s->pl->held->brain : 0);
    Vec3f v = s->pl->held->pos;
    MathUtil__OffsetPointXZByAngle(s->pl->yaw * lbl_80406F8C, 0.75f, &s->pl->pos, &v);
    fn_801E2328(s->pl->held, &v);
    s->pl->held->vel.Zero();
    s->flags |= 2;
    fn_80140B64(s->body->t, s->body->a19c);
    fn_80140BC0(s->body->t, s->body->a568);
    s->pl->held->f4fc = 0;
    fn_801E3D78(s->pl->held, 1);
    CamMgr* cam = s->pl->cam;
    if (cam->Mode() == 0xa) {
        CamMode* m = CameraList_Find(cam->set, 0xa);
        s->dist = m->dist;
        fn_800FE714(m, 0, -3.5f, 3.38999991291338e+38f);
    }
}
