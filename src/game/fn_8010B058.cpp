#include "port/types.h"
extern "C" {
extern char lbl_8036A930[], lbl_8036A910[], lbl_8036A8E8[], CAvatar__vtable[];   // player vtables
extern char lbl_8036AB78[], lbl_8036E640[], lbl_80373600[];                   // base class vtables
extern void* CopyBytes(void*, const void*, U32) asm("memmove");
extern void* SetBytes(void*, int, U32) asm("memset");
struct Hud { char pad[0x54b8]; S32 busy; };
extern GP(Hud) gGame;
extern GP(void) lbl_803C5550[];
struct Player;
void fn_80111158(Player*, int);
void fn_8004FA08(void);
void Task__KillMatching(int, int);
void SfxLoop_Stop(S32*);                   // stop sound handle
int fn_802A4D94(void*);
void fn_8011A85C(void*, Player*);         // powers: set owner
int fn_8010C2A0(Player*);
void fn_80052074(int);
void fn_80052810(void);
void CTextItem_dtor(void*, int);
void fn_801C9E40(void*, int);
void fn_80119F44(void*, int);
void fn_80182AD8(void*, int);
void fn_8014C24C(void*, int);
void fn_8013027C(void*, int);
void fn_80152EB8(void*, int);
int fn_80142708(void*, int);
int fn_80177934(void*);
void fn_8016B630(void*, int);
void fn_8011C9EC(void*, int);
void EventListener__Destroy(void*, int);
void CProtagonist__dtor(Player*, int);           // base destructor
}
struct Array {
    GP(GP(void)) data; S32 count, cap, grow, clear, extra;
    void*& operator[](int i) { return data[i]; }
    int Count() const { return count; }
    void Remove(int i) {
        if (i >= count) return;
        while (i < 0) i += count;
        void** e = data + i;
        int j = i + 1;
        int c = count - j;
        if (c > 0) CopyBytes(e, e + 1, c * sizeof(void*));
        count--;
        if (clear) SetBytes(data + count, 0, sizeof(void*));
    }
    ~Array() { if (data) delete data; }
};
struct State {
    char pad[4];
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Shutdown();
};
struct Buffer { char pad[0x10]; S32 used; };
struct Model { char pad[0xc]; GP(void) nodes; };

// base classes
struct Actor { char d[0x30]; GP(char) vt; char p34[0x4c]; GP(Model) model; char p84[0x10c]; };
struct Receiver { GP(char) vt; ~Receiver() { vt = lbl_80373600; } };
struct Events { char d[0x18]; GP(char) vt; ~Events() { EventListener__Destroy(this, 0); } };
struct Anim { char d[0x18]; GP(char) vt; ~Anim() { vt = lbl_8036E640; } };
// sub-objects
struct M22c { char d[0x104]; ~M22c() { fn_8011C9EC(this, 2); } };
struct M444 { char d[0x1128]; ~M444() { fn_8016B630(this, 2); } };
struct M43c { S32 a; GP(char) vt; M444 m; ~M43c() { vt = lbl_8036AB78; fn_80177934(this); } };
struct M156c { char d[0x258]; ~M156c() { fn_80142708(this, 2); } };
struct M17c4 { char d[0x174]; ~M17c4() { fn_80152EB8(this, 2); } };
struct M1938 { char d[0x3198]; ~M1938() { fn_8013027C(this, 2); } };
struct M4ad0 { char d[0x1110]; ~M4ad0() { fn_8014C24C(this, 2); } };
struct M5bfc { char d[0x3e4]; ~M5bfc() { fn_80182AD8(this, 2); } };
struct M5fe0 { char d[0x11c]; ~M5fe0() { fn_80119F44(this, 2); } };
struct M6394 { char d[0x198]; ~M6394() { fn_801C9E40(this, 2); } };
struct M6548 { char d[0x200]; ~M6548() { CTextItem_dtor(this, 2); } };

struct Player : Actor {
    Receiver receiver;                       // 0x190
    Events events;                           // 0x194
    Anim anim;                               // 0x1b0
    char p1cc[0x60];
    M22c m22c;
    GP(Buffer) buffer;                       // 0x330
    char p334[0xd4];
    GP(State) state;                         // 0x408
    char p40c[0x30];
    M43c m43c;
    M156c m156c;
    M17c4 m17c4;
    M1938 m1938;
    M4ad0 m4ad0;
    Array objects;                           // 0x5be0
    GP(void) powers;                         // 0x5bf8
    M5bfc m5bfc;
    M5fe0 m5fe0;
    S32 slot;                                // 0x60fc
    char p6100[8];
    S32 loop;                                // 0x6108
    char p610c[0x254];
    GP(void) name;                           // 0x6360
    S32 target;                              // 0x6364
    S32 sound3;                              // 0x6368
    char p636c[0xc];
    Array list;                              // 0x6378
    char p6390[4];
    M6394 m6394;
    S32 sound1, sound2;                      // 0x652c
    char p6534[0x14];
    M6548 text;
    GP(void) trail;                          // 0x6748
    ~Player();
};
inline Player::~Player()
{
    receiver.vt = lbl_8036A930;
    events.vt = lbl_8036A910;
    anim.vt = lbl_8036A8E8;
    vt = CAvatar__vtable;
    fn_80111158(this, 0);
    fn_8004FA08();
    target = 0;
    state->Shutdown();
    if (buffer && buffer->used) delete buffer;
    Task__KillMatching(0x1b000000, (int)0xff000000);
    if (loop) {
        SfxLoop_Stop(&loop);
        loop = 0;
    }
    if (trail) {
        fn_802A4D94(trail);
        trail = 0;
    }
    if (name) delete name;
    fn_8011A85C(powers, 0);
    fn_8010C2A0(this);
    fn_80052074(slot);
    if (gGame->busy) fn_80052810();
    if (model->nodes == lbl_803C5550[0]) model->nodes = 0;
    SfxLoop_Stop(&sound1);
    SfxLoop_Stop(&sound2);
    SfxLoop_Stop(&sound3);
    for (int i = 0; i < objects.Count(); i++) {
        void* o = objects[0];
        objects.Remove(0);
        delete o;
    }
}
// Player destructor (see the constructor fn_8010AC24): leaves its state, releases sounds, effects and owned
// allocations, empties the pointer array (popping from the front while the running index is below the shrinking
// count, so only every other element is freed, as in the original), destroys the member objects and base classes.
extern "C" void CAvatar__dtor(Player* pl, S32 flags)
{
    pl->~Player();
    CProtagonist__dtor(pl, flags);
}
