#include "port/types.h"
#include "math/vec.h"
struct Pose { Vec3f pos; Mtx33 rot; };
struct Cam;
struct Hook;
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel, acc;                      // +0x64
    char p7c[0x2f0];
    F32 yaw;                             // +0x36c
    char p370[0x5854];
    GP(Cam) cam;                         // +0x5bc4
};
struct Hook {
    char p0[0x34];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;                           // +0x64
    char p70[0x124];
    char brain[0x3a0];                   // +0x194
    F32 f534;
};
struct Control { char p0[0x27e4]; S32 mode; };
struct Links {
    S32 v[0x3a];
    void Set(int i, int x) { v[i] = x; }
};
struct Swing {
    GP(Actor) owner;
    S32 f4;
    Links links;                         // +8
    GP(Control) ctl;                     // +0xf0
    char pf4[0x5c];
    S32 f150;
    GP(Hook) hook;                       // +0x154
    char p158[0x24];
    F32 f17c, start;
    S32 f184, f188, f18c;
    GP(char) reticle;                    // +0x190
    Vec3f aim;                           // +0x194
    S32 f1a0;
    char p1a4[0x10];
    Vec3f dir;                           // +0x1b4
    F32 f1c0, f1c4, f1c8, f1cc, f1d0, f1d4, f1d8, f1dc, f1e0, f1e4;
    Vec3f savedView;                     // +0x1e8
    char bufA[0x100], bufB[0x100], bufC[0x100];   // +0x1f4
    S32 f4f4;
    F32 f4f8, f4fc, f500, f504;
};
struct Hud { char p0[0x516c]; char hint[4]; };
extern "C" {
extern F32 lbl_803D527C[];               // game clock
extern F32 lbl_80406F88;                 // degrees to radians
extern F32 lbl_80406F68;                 // pi
extern Vec3f lbl_803C63DC;               // eye offset
extern char lbl_803C63F4[];
extern char gEvents[];              // message hub
extern Vec3f lbl_803D6148;
extern GP(Hud) gGame;
void* memset(void*, int, unsigned int);
void fn_80163C28(Swing*);
void fn_8010F194(Actor*, Links*);
void fn_800557AC(char*);
void CGameMgr_ShowHint(char*, int, float, int);
float atan2f(float, float);         // atan2
float sinf(float);                // sin
float cosf(float);                // cos
int CAvatar_StartAnimation(Actor*, int, int, int, int, int);
void fn_80205600(Hook*, float);
void fn_80205680(Hook*, float);
void fn_80205704(Hook*, float);
void fn_8020679C(Hook*, char*);
int CActor_StartAnimation(Hook*, int, int, int, int);
void CEventDispatcher_Send(char*, int, int, Actor*, char*);
int fn_80214620(char*, int);             // camera mode switch
char* CameraList_Find(char*, int);           // camera mode object by id
Vec3f* fn_80217598(char*);
void fn_80217548(char*, const Vec3f&);
int fn_802174F8(char*, const Vec3f&);
void fn_80217568(char*, const Vec3f&);
char* ParticleEmitter_Create(const char*, Vec3f*, int, int, int, int, int, int, int);
Vec3f* fn_80217590(char*);
Vec3f* fn_80217588(char*);
}
static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
struct Cam {
    char p0[0x40];
    Pose cur;                            // +0x40
    char modes[0x10];                    // +0x70
    GP(char) mode;
    S32 blending;                        // +0x84
    F32 blend, t;
    char p90[4];
    Pose from;                           // +0x94
    // switch the camera mode; on success the blend restarts, or from the current pose
    void Switch(int id) {
        if (fn_80214620(modes, id)) {
            t = 0.0f;
            if (blending) { t = blend; from.pos = cur.pos; CopyMtx(from.rot, cur.rot); }
        }
    }
};
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c;
    r.m[1] = 0.0f;
    r.m[2] = -s;
    r.m[3] = 0.0f;
    r.m[4] = 1.0f;
    r.m[5] = 0.0f;
    r.m[6] = s;
    r.m[7] = 0.0f;
    r.m[8] = c;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

// Reset and (re)initialise the frog's tongue hook (+0x154 object, +0x8 state block): clear the
// counters, orient hook and body by the target's heading, copy the pose, send the spawn
// message, and set up the swing segment (+0x194..+0x1e8) and scratch buffers.
extern "C" void fn_80162004(Swing* p)
{
    p->f150 = 0;
    p->f1e4 = 0.0f;
    p->f17c = 0.0f;
    if (!p->hook) {
        fn_80163C28(p);
        return;
    }
    fn_8010F194(p->owner, &p->links);
    p->links.Set(15, 0);
    p->links.Set(16, 0);
    fn_800557AC(gGame->hint);
    CGameMgr_ShowHint(gGame->hint, 0x15, 3.0f, 0);
    p->start = lbl_803D527C[0] + 15.0f;
    p->f188 = 0;
    p->f184 = 0;
    float yaw = Atan2(-p->owner->cam->cur.rot.m[6], -p->owner->cam->cur.rot.m[8]);
    Vec3f& dir = p->dir;
    float sn = sinf(yaw);
    float cs = cosf(yaw);
    dir.Set(sn, 0.0f, cs);
    Zero(p->owner->vel);
    Zero(p->owner->acc);
    CAvatar_StartAnimation(p->owner, 0x5d00, 0, 0, 0, 1);
    p->ctl->mode = 4;
    p->owner->yaw = yaw;
    SetRotY(p->owner->rot, p->owner->yaw);
    p->hook->pos = p->owner->pos;
    fn_80205600(p->hook, 0.0f);
    fn_80205680(p->hook, yaw);
    fn_80205704(p->hook, 0.0f);
    Zero(p->hook->vel);
    p->hook->f534 = 0.0f;
    fn_8020679C(p->hook, lbl_803C63F4);
    CActor_StartAnimation(p->hook, 0x100, 0, 0, 0);
    CEventDispatcher_Send(gEvents, 0x2000c, 0, p->owner, p->hook ? p->hook->brain : 0);
    p->owner->cam->Switch(4);
    char* view = CameraList_Find(p->owner->cam->modes, 4);
    p->savedView = *fn_80217598(view);
    Mtx33 rot;
    SetRotY(rot, yaw);
    Vec3f eye = p->owner->pos + lbl_803C63DC * rot;
    fn_80217548(view, eye - p->dir * 0.625f);
    fn_802174F8(view, p->dir);
    fn_80217568(view, lbl_803D6148);
    p->reticle = ParticleEmitter_Create("Reticle", &p->aim, 0, 0, 0, 0, 0, 0, -1);
    p->aim = *fn_80217590(view) + *fn_80217588(view) * 4.0f;
    p->f1c4 = yaw;
    p->f1c0 = 0.0f;
    p->f1cc = yaw;
    p->f1c8 = 0.0f;
    p->f1d0 = 0.0f;
    p->f1d4 = yaw;
    p->f1d8 = 0.0f;
    p->f1dc = 0.0f;
    p->f1e0 = lbl_80406F88 * 5.0f;
    p->f1a0 = 0;
    p->f4f4 = 0;
    memset(p->bufA, 0, 0x100);
    memset(p->bufB, 0, 0x100);
    memset(p->bufC, 0, 0x100);
    p->f4f8 = 0.0f;
    p->f4fc = 0.0f;
    p->f500 = 0.0f;
    p->f504 = 0.0f;
}
