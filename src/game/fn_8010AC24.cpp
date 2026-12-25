#include "port/types.h"
#include "math/vec.h"
struct Player;
extern "C" {
extern char kClass_Avatar[];                                                   // class info
extern char lbl_8036A930[], lbl_8036A910[], lbl_8036A8E8[], CAvatar__vtable[];   // player vtables
extern char lbl_8036E640[], lbl_80373600[];                                   // base class vtables
extern char lbl_8036D610[], lbl_8036AB58[];                                   // lazy value vtables
int fn_802500A0(void*, char*);           // base constructor
int EventListener__Construct(void*);
int fn_8011C8FC(void*);
int fn_8016B2F4(void*, Player*);         // state / power sub-object constructors
int fn_80146688(void*, Player*);
int fn_80124430(void*, Player*);
int fn_8014264C(void*, Player*);
int fn_80152E44(void*, Player*);
int fn_8012FB14(void*, Player*);
int fn_80151720(void*, Player*);
int fn_8014C13C(void*, Player*);
int fn_80129B68(void*, Player*);
int fn_8011E73C(void*, Player*);
int fn_80003AF4(void*, Player*);
int fn_80165AF4(void*, Player*);
int fn_8011D7C0(void*, Player*);
int fn_80119EF4(void*, Player*);
int fn_801C9E10(void*, Player*);
int CTextItem_ctor(void*);
void fn_8011A85C(void*, Player*);         // powers: set owner
int fn_80118F64(Player*);
}
inline void* operator new(unsigned, void* p) { return p; }
// growable pointer array: 8 slots, grow by 8
struct Array {
    GP(GP(void)) data; S32 count, cap, grow, clear, extra;
    Array(int n) {
        data = new GP(void)[n];
        count = 0;
        cap = n;
        clear = 0;
        grow = n;
        extra = 0;
    }
};
// base classes
struct Actor {
    char d[0x24]; S32 f24; char p28[8]; GP(char) vt; char p34[0x64]; GP(void) receiver; char p9c[0xf4];
    Actor(char* info) { fn_802500A0(this, info); }
};
struct Receiver { GP(char) vt; Receiver() { vt = lbl_80373600; } };
struct Events { char d[0x18]; GP(char) vt; Events() { EventListener__Construct(this); } };
struct Anim { char d[0xc]; S32 fc; char p10[8]; GP(char) vt; Anim() { fc = 0; vt = lbl_8036E640; } };
struct Handle { S32 h; Handle() { h = 0; } };
// a value computed on demand by a member function of the owner
typedef void (Player::*Method)();
struct LazyBase { S32 valid; GP(char) vt; LazyBase() { vt = lbl_8036D610; valid = 0; } };
struct Lazy : LazyBase { GP(Player) owner; Method fn; F32 value; Lazy() { vt = lbl_8036AB58; owner = 0; fn = 0; } };
// sub-objects
struct M22c { char d[0x104]; M22c() { fn_8011C8FC(this); } };
#define SUB(name, size, ctor) struct name { char d[size]; name(Player* p) { ctor(this, p); } }
SUB(M43c, 0xd18, fn_8016B2F4);
SUB(M1154, 0x284, fn_80146688);
SUB(M13d8, 0x194, fn_80124430);
SUB(M156c, 0x258, fn_8014264C);
SUB(M17c4, 0x174, fn_80152E44);
SUB(M1938, 0x2a7c, fn_8012FB14);
SUB(M43b4, 0x71c, fn_80151720);
SUB(M4ad0, 0x604, fn_8014C13C);
SUB(M50d4, 0x544, fn_80129B68);
SUB(M5618, 0x14, fn_8011E73C);
SUB(M562c, 0x1c, fn_80003AF4);
SUB(M5648, 0x558, fn_80165AF4);
SUB(M5bfc, 0x3e4, fn_8011D7C0);
SUB(M5fe0, 0x11c, fn_80119EF4);
SUB(M6394, 0x1c, fn_801C9E10);
struct M6548 { char d[0x1ec]; M6548() { CTextItem_ctor(this); } };

struct PlayerBase : Actor {
    Receiver rcv;                            // 0x190
    Events events;                           // 0x194
    Anim anim;                               // 0x1b0
    S32 f1cc; char p1d0[0x10]; S32 f1e0; char p1e4[4]; S32 f1e8; char p1ec[0x20]; S32 f20c; char p210[4];
    Handle f214; char p218[0x10]; S32 f228;
    PlayerBase() : Actor(kClass_Avatar) {
        rcv.vt = lbl_8036A930;
        events.vt = lbl_8036A910;
        anim.vt = lbl_8036A8E8;
        vt = CAvatar__vtable;
    }
};
struct Player : PlayerBase {
    M22c m22c;                               // 0x22c
    S32 f330; char p334[0x30]; S32 f364; char p368[0x54];
    S32 f3bc[19];
    S32 state;                               // 0x408
    GP(void) states[12];                     // 0x40c
    M43c m43c; M1154 m1154; M13d8 m13d8; M156c m156c; M17c4 m17c4; M1938 m1938; M43b4 m43b4; M4ad0 m4ad0;
    M50d4 m50d4; M5618 m5618; M562c m562c; M5648 m5648;
    S32 f5ba0, f5ba4, f5ba8;
    Lazy lazy;                               // 0x5bac
    S32 f5bc4; char p5bc8[0x18];
    Array objects;                           // 0x5be0
    GP(void) powers;                         // 0x5bf8
    M5bfc m5bfc; M5fe0 m5fe0;
    S32 slot, f6100; char p6104[0x8c];       // 0x60fc
    Vec3f v6190[20]; F32 f6280[20]; S32 f62d0[20];
    S32 f6320; U8 r, g, b, a;                // 0x6320
    char p6328[0x3c]; S32 f6364, f6368, f636c; F32 f6370; S32 f6374;
    Array list;                              // 0x6378
    char p6390[4];
    M6394 m6394;
    S32 f63b0[9], f63d4[24], f6434[3], f6440[16], f6480[12];
    S32 f64b0, f64b4; char p64b8[0x1c]; S32 f64d4, f64d8, f64dc, f64e0; char p64e4[0x40]; S32 f6524;
    Handle f6528, f652c, f6530;
    F32 f6534, f6538, f653c, f6540; S32 f6544;
    M6548 text;                              // 0x6548
    Player(void* pw);
};
// The members are built here; the field defaults stay in the body of fn_8010AC24 (float literals in an inline are
// loaded later than in retail).
inline Player::Player(void* pw)
    : m43c(this), m1154(this), m13d8(this), m156c(this), m17c4(this), m1938(this), m43b4(this), m4ad0(this),
      m50d4(this), m5618(this), m562c(this), m5648(this), objects(8), powers(pw), m5bfc(this), m5fe0(this),
      list(8), m6394(this)
{
}
// Player constructor: base classes, the state and power sub-objects with the table of pointers to them (+0x40c),
// two pointer arrays, HUD text, and the defaults of the player fields.
extern "C" Player* fn_8010AC24(Player* p, void* powers)
{
    new (p) Player(powers);
    p->states[5] = &p->m17c4;
    p->states[6] = &p->m156c;
    p->states[11] = &p->m1938;
    p->states[8] = &p->m43b4;
    p->states[7] = &p->m4ad0;
    p->states[9] = &p->m5648;
    p->states[10] = &p->m13d8;
    p->states[4] = &p->m50d4;
    p->states[3] = &p->m43c;
    p->states[2] = &p->m1154;
    p->states[1] = &p->m5618;
    p->states[0] = &p->m562c;
    p->state = 0;
    p->f5ba0 = 0;
    p->f5ba4 = 1;
    p->f5ba8 = 0;
    p->r = 0xff;
    p->g = 0xff;
    p->b = 0xff;
    fn_8011A85C(p->powers, p);
    p->f5bc4 = 0;
    p->f330 = 0;
    p->f364 = 1;
    p->f64b0 = 0;
    p->f64b4 = 0;
    p->f64d4 = 0;
    p->f64d8 = 0;
    p->f64dc = 0;
    p->f6364 = 0;
    p->f64e0 = 0;
    p->f1cc = 0;
    p->f6374 = 0;
    p->f1e0 = 1;
    p->receiver = &p->rcv;
    p->f228 = 0;
    int i;
    for (i = 0; i < 19; i++) p->f3bc[i] = 0;
    p->f6100 = 0;
    p->f20c = 0;
    for (i = 0; i < 20; i++) {
        p->v6190[i].Set(0.0f, 0.0f, 0.0f);
        p->f6280[i] = 0.0f;
        p->f62d0[i] = 0;
    }
    p->f6524 = 0;
    p->f6534 = 1.0f;
    p->f653c = 0.0f;
    p->f6538 = 1.0f;
    p->f636c = 0;
    p->f6370 = 0.0f;
    for (i = 0; i < 24; i++) p->f63d4[i] = -1;
    for (i = 0; i < 3; i++) p->f6434[i] = -1;
    for (i = 0; i < 16; i++) p->f6440[i] = -1;
    for (i = 0; i < 12; i++) p->f6480[i] = -1;
    for (i = 0; i < 9; i++) p->f63b0[i] = -1;
    p->f24 = 0;
    p->f6320 = 0;
    p->f1e8 = 0;
    fn_80118F64(p);
    p->f6540 = 0.0f;
    return p;
}
