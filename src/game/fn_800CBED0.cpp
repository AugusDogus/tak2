// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-sweep: prange=0x92000944:0:3 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=0,0x803D5298=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=0,0x803D5298=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=5,0x803D5298=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=5,0x803D5298=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,a1+0x908=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00006f00
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Anim { char p0[0xa]; S16 id; };
struct Model { char p0[2]; U16 f2; char p1[0xf0 - 4]; GP(Anim) anim; };
struct Body { char p0[0x10c]; U32 flags; };
struct Link { VS5(a) virtual Body* Owner(); };
// Effects object (vptr at +0xe8)
struct Rumble { char pad[0xe8]; virtual void f0(); VS5(a) virtual void Shake(int, int, int); virtual void Stop(int); };
struct Pad { GP(Rumble) rumble; };
struct Input {
    char p0[4]; GP(Pad) pad; char p8[4]; S32 fc;
    void Refresh() { int v = 0; if (pad) v = 1; fc = v; }
};
struct Meter { char p0[0x108]; F32 value; };
// Player (vptr at +0x30)
struct Walker { char p0[0x30]; virtual void f0(); VS8(a) VS2(b) virtual void SetActive(int); };
struct Player : Walker {
    char p34[0x80 - 0x34];
    GP(Model) model;        // +0x80
    char p84[0x21c - 0x84];
    F32 health;             // +0x21c
    char p220[0x32c - 0x220];
    S32 f32c;               // +0x32c
    GP(Input) input;        // +0x330
    char p334[0x36c - 0x334];
    F32 f36c;               // +0x36c
    char p370[0x5bf8 - 0x370];
    GP(Meter) meter;        // +0x5bf8
};
struct Creature {
    char p0[0x28];
    GP(Body) carrier;       // +0x28
    char p2c[8];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    char p64[0x374 - 0x64];
    GP(Link) follow;        // +0x374
    GP(Body) owner;         // +0x378
    char p37c[0x870 - 0x37c];
    S32 perched;            // +0x870
    char p874[0x890 - 0x874];
    F32 hitTime;            // +0x890
    S32 hits;               // +0x894
    char p898[0x8f0 - 0x898];
    S32 f8f0;               // +0x8f0
    char p8f4[0x908 - 0x8f4];
    GP(Player) target;      // +0x908
    char p90c[0x91c - 0x90c];
    F32 yaw;                // +0x91c
    char p920[0x934 - 0x920];
    S32 phase;              // +0x934
    char p938[0x944 - 0x938];
    S32 step;               // +0x944
    F32 time;               // +0x948
    char p94c[0x960 - 0x94c];
    S32 busy;               // +0x960
    F32 busySince;          // +0x964
    F32 fullTime;           // +0x968
    char p96c[0xa20 - 0x96c];
    S32 moveOn, turnOn, headingOn;       // +0xa20
    F32 speed, wantHeading, turnTime;    // +0xa2c
    char pa38[0xaac - 0xa38];
    GP(Vec3f) perches[5];   // +0xaac
    S32 perch;              // +0xac0
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Follow(Link* w);
};
// HUD object (vptr at +0x198)
struct Hud { char pad[0x198]; virtual void hh0(); VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS1(p) virtual void Show(int); };
struct Level { char p0[4]; S32 id; };
struct World {
    char p0[0x3a0];
    GP(Level) level;        // +0x3a0
    char p3a4[0x388c - 0x3a4];
    GP(Hud) hud;            // +0x388c
    char p3890[0x38dc - 0x3890];
    S32 swallowed;          // +0x38dc
};
struct Clock { char p0[0x20]; F32 now; char p24[0x18]; S32 mode; };
extern "C" {
extern Clock lbl_803D525C;
extern GP(World) lbl_80404F64;
extern U32 lbl_80405708;                 // flag bits given to linked targets
extern char lbl_803BF0E0[];
void fn_8003371C(char*, const char*, int);
int fn_800543DC(Pad*, int, int);
int fn_80054618(Pad*, int, int);
void fn_800B65C8(Creature*, int);         // set state
void fn_800B6808(Creature*, int);         // set action
void fn_800B6A34(Creature*, int);
void fn_8010F108(Player*, int);
void fn_8010F408(Player*, Vec3f*, float);
void fn_8010F474(Player*, Vec3f*, float);
void fn_80111894(Player*, Vec3f*, float);
void fn_80115A54(Player*, float);
int fn_8011B0F8(Meter*, int, float);
int fn_801C0BFC(const char*, Vec3f*, int);
void fn_8023AF58(Creature*, float);
int fn_8023B8C8(Creature*, int, int, int, int);   // play animation
int fn_8028D774(const char* name, Vec3f* pos, int, int, int, float, float, int, float, float, int, int, int, int);
}
inline void Creature::Follow(Link* w)
{
    follow = w;
    if (w) {
        carrier = w->Owner();
        owner = follow->Owner();
        if (lbl_80405708) owner->flags |= lbl_80405708;
    } else {
        carrier = 0;
        owner = 0;
    }
}
static inline Link* AsLink(Player* n) { Link* a = 0; if (n) a = (Link*)((char*)n + 0x190); return a; }
static inline void SetYZ(Vec3f& v, float y, float z) { v.x = 0.0f; v.y = y; v.z = z; }
static inline void Place(Player* p, Vec3f& v)
{
    fn_8010F408(p, &v, v.y + 1.0f);
    fn_8010F474(p, &v, 0.75f);
}
// Swallow state of the angler (phase 0, 1, 5): 0 = set-up, 1 = holds the player, who is hurt every second and can
// hit back, 5 = release (step 0..3: lift, throw, explode, next perch).
extern "C" void fn_800CBED0(Creature* s)
{
    Vec3f v;
    if (s->f8f0 || s->target->model->anim->id == 0x6f00) {
        fn_800B65C8(s, 1);
        return;
    }
    Input* in = s->target->input;
    Pad* pad = in->pad;
    if (s->busy) return;
    switch (s->phase) {
    case 0:
        if (lbl_803D525C.mode) {
            pad->rumble->Stop(1);
            pad->rumble->Shake(2000, 406, 0);
        }
        if (lbl_80404F64->level->id == 5) {
            fn_8003371C(lbl_803BF0E0, "DR3_300", 2);
            fn_8003371C(lbl_803BF0E0, "DR3_270", 2);
            fn_8003371C(lbl_803BF0E0, "DR3_280", 2);
            fn_8003371C(lbl_803BF0E0, "DR3_290", 2);
        }
        s->step = 0;
        s->wantHeading = s->yaw;
        s->turnTime = 0.0f;
        s->headingOn = 1;
        s->turnOn = 1;
        fn_8023B8C8(s, 0x800, 1, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busySince = lbl_803D525C.now;
        break;
    case 1: {
        if ((s->target->model->f2 & 1) == 0) {
            s->target->SetActive(1);
            s->Follow(AsLink(s->target));
            fn_80111894(s->target, &s->pos, s->target->f36c);
            fn_8010F108(s->target, 1);
            fn_8010F108(s->target, 0);
            lbl_80404F64->swallowed = 1;
            in = s->target->input;
            in->Refresh();
            s->fullTime = 0.0f;
            s->time = lbl_803D525C.now + 1.0f;
            s->hitTime = 0.0f;
            s->hits = 0;
            break;
        }
        float now = lbl_803D525C.now;
        if (now > s->time) {
            s->time = now + 1.0f;
            fn_80115A54(s->target, s->target->health - 0.05f);
            lbl_80404F64->hud->Show(0);
            fn_8011B0F8(s->target->meter, 1, 100.0f);
            if (s->target->health <= 0.0f) {
                s->Follow(0);
                lbl_80404F64->swallowed = 0;
                fn_8010F108(s->target, 1);
                fn_800B65C8(s, 1);
            }
        }
        if (fn_800543DC(pad, 1, 1)) {
            Vec3f p = s->pos;
            p.y += 0.7f;
            fn_8028D774("NMAnglerInsideHit", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_8023B8C8(s, 0xe00, 1, 0, 0);
            s->hitTime = now + 1.0f;
            s->hits++;
            if (s->hits > 15) {
                s->step = 0;
                fn_800B6808(s, 5);
            }
        } else if (s->hitTime != 0.0f && now > s->hitTime) {
            s->hitTime = 0.0f;
            s->hits = 0;
            fn_8023B8C8(s, 0xd00, 0, 0, 0);
        }
        if ((fn_80054618(pad, 4, 1) || fn_80054618(pad, 7, 1)) && s->target->meter->value > 50.0f) {
            if (s->fullTime == 0.0f) {
                fn_8023B8C8(s, 0xf00, 0, 0, 0);
                s->fullTime = now + 2.0f;
            } else if (now > s->fullTime) {
                fn_8023B8C8(s, 0xc00, 0, 0, 0);
                fn_800B6808(s, 5);
                s->step = 2;
                s->busy = 1;
                s->busySince = lbl_803D525C.now;
            }
        } else if (s->fullTime != 0.0f) {
            fn_8023B8C8(s, 0x1000, 0, 0, 0);
            s->fullTime = 0.0f;
        }
        break;
    }
    case 5:
        lbl_80404F64->swallowed = 0;
        if (s->step == 0) {
            s->step = 1;
            fn_8023B8C8(s, 0xa00, 1, 0, 0);
            s->busy = 1;
            s->busySince = lbl_803D525C.now;
        } else if (s->step == 1) {
            SetYZ(v, 0.0f, 5.5f);
            v = v * s->Rot();
            Player* pl = s->target;
            v = v + s->Pos();
            fn_8010F108(pl, 1);
            pl->SetActive(0);
            Place(pl, v);
            if (pl->f32c == 0xb) pl->f32c = 0xc;
            s->step = 3;
            s->busy = 1;
            s->busySince = lbl_803D525C.now;
        } else if (s->step == 2) {
            Vec3f p = s->pos;
            p.y += 1.0f;
            s->target->SetActive(0);
            fn_8010F108(s->target, 1);
            fn_801C0BFC("angler_explode", &s->pos, 0);
            fn_8028D774("BarrelExp", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_8023AF58(s, 0.0f);
        } else if (s->step == 3) {
            Vec3f p = s->pos;
            p.y += 0.8f;
            if (s->perched) {
                do {
                    if (++s->perch > 4) s->perch = 0;
                } while (!s->perches[s->perch]);
            }
            fn_800B6A34(s, 4);
            fn_8028D774("NMAnglerFadeIn", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B65C8(s, 1);
        }
        break;
    }
}
