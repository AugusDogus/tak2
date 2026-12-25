// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=9 PPC_POKE=a1+0x64b4=1,a1+0x64b0=0,a1+0x5bcc=0xa,a1+0x5bc8=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=9 PPC_POKE=a1+0x64b4=1,a1+0x64b0=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=10 PPC_POKE=a1+0x64b4=1,a1+0x64b0=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=10 PPC_POKE=a1+0x64b4=1,a1+0x64b0=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x64b4=1,a1+0x5bcc=3,a1+0x5bc8=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0x3f800000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0xbf800000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0x3b000000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0xbb000000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1,fn_8013D230=15 PPC_POKE=a1+0x32c=0xb
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=a1+0x32c=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=32,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=32,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=31,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=31,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=40,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=40,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=28,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=28,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=5,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=5,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=5
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=5
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=12
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=12
#include "port/types.h"
#include "math/vec.h"
struct Rot {
    F32 m[9];
    Rot& operator=(const Rot& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Player;
struct CamModeBase {                     // camera mode object
    char pad[0xc];
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual int Id();                    // slot 4
};
struct CamMode : CamModeBase {
    GP(Player) target;                   // +0x10
    S32 f14;
};
struct Modes { char pad[0x10]; GP(CamMode) cur; };
struct State {                           // player state (vptr at +4)
    S32 pad;
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual int Check();                 // slot 6
    virtual State* Begin();                 // slot 7
    virtual void End();                  // slot 8
    virtual State* Again();                 // slot 9
    virtual void Update(float);          // slot 10
};
struct States { GP(State) s[12]; State* Get(int i) { return s[i]; } };
struct Tuning { char p0[0xc0]; F32 fc0, fc4; char pc8[0x100 - 0xc8]; float Need() const { return fc0; } float Drain() const { return fc4; } };
struct Powers {                          // the player's power set
    char p0[0x108]; F32 mana; char p10c[0x1b8 - 0x10c]; S32 cur;
    float Mana(float max) { return mana / max; }
    int On() { int r = 1; if (cur == 0) r = 0; return r; }
};
struct Weapon { char p0[0x3a8]; };
struct Rig;
struct Model;
struct Level { S32 f0, id; };
struct Game { char p0[0x3a0]; GP(Level) level; int World() const { return level->id; } };
struct Hud { char p0[0x54b8]; S32 on; };
struct Clock { char p0[0x1c]; F32 dt; };
struct LevelRow { char p0[0x20]; U32 flags; char p24[0x10]; };
struct Msg { Vec3f pos; S32 fc; S32 target; };
extern "C" {
extern GP(Game) lbl_80404F64;
extern GP(Hud) lbl_80404EDC;
extern GP(Rig) lbl_8040572C;
extern char lbl_803D5340[];
extern LevelRow lbl_80399440[];
extern Clock lbl_803D525C;
int fn_8029B7F4(Vec3f*);
int fn_802ABEEC(Model*, int);
void fn_801110C8(Player*);
int fn_80116428(Player*);
int fn_8011B3E8(Powers*);
int fn_8011A730(Powers*);
float fn_80182684(Powers*, int);
void fn_8028741C(U32, int);
int fn_80287730(U32);                    // handle -> object
int fn_802935D0(int);
int fn_80293654(int);
void fn_80111B88(Player*, int);
void fn_8011B154(Powers*, int, float);
void fn_80052178(int, int, float);
void fn_80052884(float);
int fn_8013D230(State*);
void fn_8005241C(int, int);
void fn_80052A6C(int);
void fn_80119978(char*);
void fn_80215158(Rig*, float);
CamMode* fn_8021467C(Modes*, int);       // camera mode object by id
void fn_800FC350(CamMode*);
int fn_80214620(Modes*, int);            // camera mode switch
void fn_801CA6EC(char*, int, void*, Player*, int);   // in a3=3
void fn_8021764C(CamMode*, Player*, int, int);
void fn_801188B0(Player*, float);
void fn_80111B44(Player*);
void fn_8011DA3C(Weapon*);
void fn_8011D460(Tuning*);
}
struct Rig {
    char p0[0x40];
    Vec3f pos; Rot rot;                  // +0x40, +0x4c
    Modes modes;                         // +0x70
    S32 blend; F32 time, left;           // +0x84
    char p90[4];
    Vec3f fromPos; Rot fromRot;          // +0x94, +0xa0
    void Start() { left = time; fromPos = pos; fromRot = rot; }
    void SetMode(int id) { if (fn_80214620(&modes, id)) Start(); }
};
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x40]; GP(Model) model; char p84[0x224 - 0x84];
    F32 timer; char p228[4]; Tuning tuning; S32 state; GP(char) rider; char p334[0x368 - 0x334];
    S32 onGround; char p36c[0x3bc - 0x36c]; GP(S32) flags[19]; GP(State) result; States states;
    char p43c[0x5bc4 - 0x43c]; GP(Rig) cam; GP(State) camFor; S32 camMode; char p5bd0[0x5bf8 - 0x5bd0];
    GP(Powers) powers; Weapon weapon; char p5fa4[0x60fc - 0x5fa4]; S32 slot; char p6100[4]; U32 fx;
    char p6108[0x64b0 - 0x6108]; S32 f64b0, f64b4; char p64b8[0x6540 - 0x64b8]; F32 f6540;
};
// Moves v toward z by d, not past it.
static inline void Approach(F32& v, float z, float d)
{
    if (v > z) {
        v -= d;
        if (v < z) v = z;
    } else if (v < z) {
        v += d;
        if (v > z) v = z;
    }
}

static inline bool Nz(float a) { bool r = true; if (a == 0.0f) r = false; return r; }
// Main per-frame update of the player object T: picks and runs the player state (T+0x40c state table, current T+0x32c, object
// T+0x408), animates the pad/camera helpers, applies the pending camera change (+0x5bcc / +0x64b4), the damping of T[0x224] and
// the speed decay at +0x6540, then lets the state's Update/Enter finish the frame.
extern "C" void fn_80111C84(Player* T)
{
    int i;
    T->onGround = fn_8029B7F4(&T->pos);
    if (!T->onGround) return;
    if ((S16)fn_802ABEEC(T->model, 0) == 1) fn_801110C8(T);
    fn_80116428(T);
    fn_8011B3E8(T->powers);
    if (!(T->powers->cur >= 9 && T->powers->cur <= 12) && fn_8011A730(T->powers)) {
        float need = T->tuning.Need();
        if (!(fn_80182684(T->powers, 0x14) < need)) {
            if (T->fx) {
                fn_8028741C(T->fx, 1);
                fn_802935D0(fn_80287730(T->fx));
            }
            fn_80111B88(T, 1);
        } else {
            if (T->fx) fn_80293654(fn_80287730(T->fx));
            fn_80111B88(T, 0);
        }
    } else {
        if (!T->powers->On() || T->powers->cur == 0x18 || T->powers->cur == 0x19 || T->powers->cur == 0x1a)
            fn_8011B154(T->powers, 0, T->tuning.Drain() * lbl_803D525C.dt);
        if (T->fx) fn_80293654(fn_80287730(T->fx));
        fn_80111B88(T, 0);
    }
    float mana = T->powers->Mana(2000.0f);
    fn_80052178(T->slot, fn_8011A730(T->powers), mana);
    if (lbl_80404EDC->on) fn_80052884(T->powers->mana);
    if ((T->state == 11 && fn_8013D230(T->states.Get(11)) == 15) || T->state == 0 || lbl_80404F64->level->id == 0) {
        fn_8005241C(T->slot, 1);
        if (lbl_80404EDC->on) fn_80052A6C(1);
    }
    if (T->rider) fn_80119978(T->rider);
    for (i = 0; i <= 11; i++) T->states.Get(i)->Update(lbl_803D525C.dt);
    if (lbl_80404F64->level->id == 0x1c) T->pos.z = 0.0f;
    for (i = 0; i <= 11; i++) {
        if (T->states.Get(i)->Check()) {
            if (i != T->state) {
                if (T->state <= 11) T->states.Get(T->state)->End();
                T->result = T->states.Get(i)->Begin();
                T->state = i;
                if (T->rider) fn_80119978(T->rider);
            } else {
                T->result = T->states.Get(i)->Again();
            }
            break;
        }
    }
    for (i = 0; i < 19; i++) {
        if (T->flags[i]) *T->flags[i] = 0;
    }
    if (T->camMode && T->camFor != T->result) {
        fn_80215158(T->cam, 1.0f);
        if (T->camMode == 10) fn_800FC350(fn_8021467C(&T->cam->modes, 10));
        T->cam->SetMode(T->camMode);
        T->camMode = 0;
    }
    int mode = lbl_8040572C->modes.cur->Id();
    if (T->f64b4) {
        int next = -1;
        switch (mode) {
        case 9:
            if (!T->f64b0) {
                next = 10;
            } else {
                PORT_TEMP0(S32, ok);
                ok = fn_8021467C(&lbl_8040572C->modes, 9)->f14;
                fn_801CA6EC(lbl_803D5340, 0x20003, &ok, T, 0);
                if (ok) next = 9;
            }
            break;
        case 10:
            if (T->f64b0) next = 9;
            break;
        }
        if (next == 9) {
            PORT_TEMP0(Msg, msg);
            msg.pos = T->pos;
            msg.target = 0;
            fn_801CA6EC(lbl_803D5340, 0x20004, &msg, T, 0);
            fn_8021764C(fn_8021467C(&lbl_8040572C->modes, 9), T, msg.target, 0);
        }
        if (next != -1) lbl_8040572C->SetMode(next);
        T->f64b4 = 0;
    }
    if (!(lbl_80399440[lbl_80404F64->level->id].flags & 0x80) || lbl_80404F64->level->id == 0x1f
        || lbl_80404F64->level->id == 0x28 || (lbl_80404F64->level->id == 0x20 && T->f6540 > 0.0f))
        fn_801188B0(T, 3.0f);
    if (lbl_80404F64->World() == 0x20 && T->f6540 > 0.0f) T->f6540 -= lbl_803D525C.dt;
    fn_80111B44(T);
    if (Nz(T->timer)) Approach(T->timer, 0.0f, lbl_803D525C.dt);
    fn_8011DA3C(&T->weapon);
    T->result->Begin();
    fn_8011D460(&T->tuning);
}
