#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000 PPC_POKE=0x803C64B8=0x34,0x92600028=0x3fc00000,0x9260002c=0x40000000,a1+0x3a4=0x92700000,0x92700028=0x40200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000 PPC_POKE=0x803C64B8=0x42,0x92600028=0x3fc00000,0x9260002c=0x40000000,a1+0x3a4=0x92700000,0x92700028=0x40200000
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
inline void* operator new(unsigned, void* p) { return p; }
extern "C" {
extern char lbl_80373740[], lbl_8036E668[], lbl_8036E688[], lbl_8036EAB8[];   // vtables
extern char lbl_80371FE0[], lbl_80371128[], lbl_80370C60[];                   // vtables
extern S32 lbl_803A693C[];               // heap selector
extern S32 lbl_803C64B8[];               // current level id
int fn_801BA014(int);                    // select heap, returns the previous one
int fn_80309170(void);
}
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

// Menu screens: allocated from the selected heap.
struct Sprite { char d[0x19c]; Sprite() asm("fn_802D208C"); };
struct Panel { char d[0xab0c]; Panel() asm("fn_802CE2C4"); };
struct SaveScreen { char d[8]; GP(char) vt; char e[0x344e4 - 0xc]; SaveScreen() asm("fn_8003DCC8"); };
struct SaveScreenVt : SaveScreen { SaveScreenVt() { vt = lbl_80371FE0; } };
struct SaveScreen2 : SaveScreenVt {
    Sprite s0, s1, s2, s3, s4, s5;
    SaveScreen2() {}
};
struct Menu { char d[0x198]; GP(char) vt; char e[0x46668 - 0x19c]; Menu() asm("fn_80043BDC"); };
struct Menu2Vt : Menu { Menu2Vt() { vt = lbl_80371128; } };
struct Menu2 : Menu2Vt {
    Panel a, b;
    char tail[0x5bd04 - 0x5bc80];
    Menu2() {}
};
struct Menu3 : Menu {
    char tail[0x466f0 - 0x46668];
    Menu3() { vt = lbl_80370C60; }
};
struct Hud { char d[0x6cf28]; S32 f6cf28; char e[8]; S32 f6cf34; char f[0x8ae04 - 0x6cf38]; Hud() asm("fn_80058290"); };

// Per player state: two of each.
struct Slot { char d[0x228]; Slot() asm("fn_802F7794"); };
struct Camera { char d[0xe0]; Camera() asm("fn_80214700"); };
struct P1dd0 { char d[0x410]; P1dd0() asm("fn_801006E4"); };
struct P25f0Base { char d[0xc]; GP(char) vt; char e[0x5c - 0x10]; P25f0Base() asm("fn_80218648"); };
struct P25f0 : P25f0Base { P25f0() { vt = lbl_8036EAB8; } };
struct P26a8 { char d[0x38]; P26a8() asm("fn_80217E7C"); };
struct P2718 { char d[0x198]; P2718() asm("fn_80100E6C"); };
struct P2a48 { char d[0x3c]; P2a48() asm("fn_801007C4"); };
struct P2ac0 { char d[0x24]; P2ac0() asm("fn_80217068"); };
struct P2b08 { char d[0x44]; P2b08() asm("fn_80217384"); };
struct P2b90 { char d[0x60]; P2b90() asm("fn_802175A0"); };
extern "C" int fn_801000AC(void*, int);
struct P2c50 { char d[0x44]; P2c50() { fn_801000AC(this, 0); } };
struct P2cd8 { char d[0x20]; P2cd8() asm("fn_80101FA8"); };
struct P2d18 { char d[0x260]; P2d18() asm("fn_800F48C8"); };
struct P31d8 { char d[0x44]; P31d8() asm("fn_800FF7B8"); };
struct P3260 { char d[0x38]; P3260() asm("fn_800FFE44"); };
struct P32d0 { char d[0x12c]; P32d0() asm("fn_80102180"); };
struct P3528 { char d[0x6c]; P3528() asm("fn_80104CDC"); };
struct P3600 { char d[0xb4]; P3600() asm("fn_80106A6C"); };
struct P3768 { char d[0x58]; P3768() asm("fn_8000512C"); };

struct M1bf0 { char d[0x20]; M1bf0() asm("fn_80057EF0"); };
struct M1bac { char d[0x44]; M1bac() asm("fn_802F5748"); };
struct M1b58 { char d[0x54]; M1b58() asm("fn_802EC3B4"); };
struct M1ae0 { char d[0x78]; M1ae0() asm("fn_802F1F68"); };
struct M164c { char d[0x28]; M164c() asm("fn_802567C4"); };
struct M1638 { char d[0x14]; M1638() asm("fn_80256DA0"); };
struct M534 { char d[4]; char query[0x1100]; M534() asm("fn_8021B728"); };
struct M410 { char d[0x11c]; S32 f11c, f120; M410() asm("fn_802577A0"); };
struct M3818 { char d[0x5c]; S32 f5c; M3818() asm("fn_801CD438"); };
struct M20 { char d[8]; M20() asm("fn_800865B8"); };
struct List {
    GP(void) head; GP(void) tail; S32 owns; S32 count;
    List() { tail = 0; head = 0; owns = 1; count = 0; }
};
struct WorldBase { GP(char) vt; WorldBase() { vt = lbl_80373740; } };
struct ListenerBase { char d[0x18]; ListenerBase() asm("fn_801CA3F4"); };
struct Listener : ListenerBase { GP(char) vt; Listener() {} };
struct LevelInfo { char d[0x10]; U32 checkpoints; char e[0x28 - 0x14]; F32 f28, f2c; };
struct Vtables : WorldBase, Listener {
    Vtables() { Listener::vt = lbl_8036E668; WorldBase::vt = lbl_8036E688; }
};
struct World : Vtables {
    M20 f20;
    S32 f28, f2c, f30, f34, f38, f3c, f40;
    char pad44[0x54 - 0x44];
    Vec3f pos[2];
    F32 yaw[2];
    Vec3f f74[2][20];
    F32 f254[2][20];
    S32 f2f4[2][20];
    char pad394[0x39c - 0x394];
    S32 f39c;
    GP(LevelInfo) info;
    S32 f3a4, f3a8, f3ac, f3b0, f3b4;
    F32 f3b8, f3bc, f3c0, f3c4, f3c8, f3cc;
    char pad3d0[8];
    S32 f3d8;
    GP(void) players[2];
    S32 count;
    S32 f3e8[2];
    GP(char) names[2];
    S32 nameCount;
    F32 f3fc, f400, f404, f408;
    char pad40c[4];
    M410 f410;
    M534 f534;
    M1638 f1638;
    M164c f164c;
    List list;
    Slot slots[2];
    char pad1ad4[0x1ae0 - 0x1ad4];
    M1ae0 f1ae0;
    M1b58 f1b58;
    M1bac f1bac;
    M1bf0 f1bf0;
    Camera cams[2];
    P1dd0 a1dd0[2];
    P25f0 a25f0[2];
    P26a8 a26a8[2];
    P2718 a2718[2];
    P2a48 a2a48[2];
    P2ac0 a2ac0[2];
    P2b08 a2b08[2];
    P2b90 a2b90[2];
    P2c50 a2c50[2];
    P2cd8 a2cd8[2];
    P2d18 a2d18[2];
    P31d8 a31d8[2];
    P3260 a3260[2];
    P32d0 a32d0[2];
    P3528 a3528[2];
    P3600 a3600[2];
    P3768 a3768[2];
    M3818 f3818;
    GP(SaveScreen2) f3878;
    GP(Menu2) f387c;
    GP(Menu3) f3880;
    S32 f3884, f3888;
    GP(Hud) hud;
    char pad3890[8];
    S32 f3898;
    F32 f389c[4];
    S32 f38ac, f38b0, f38b4, f38b8, f38bc, f38c0, f38c4, f38c8;
    F32 f38cc;
    char pad38d0[0x38dc - 0x38d0];
    S32 f38dc;
    char pad38e0[0x38f4 - 0x38e0];
    S32 f38f4, f38f8, f38fc, f3900, f3904;
    World(int a, LevelInfo* level);
};
extern "C" {
extern GP(World) lbl_80404F64;               // the world
extern GP(World) lbl_80404F68;
extern GP(M410) lbl_80405774;
extern GP(M534) lbl_80405750;
extern GP(char) lbl_80405754;
extern GP(M1638) lbl_80405780;
extern GP(M164c) lbl_8040577C;
extern GP(Camera) lbl_8040572C;
extern GP(M3818) lbl_804056B0;
}
// World constructor: base/derived vtables, the per-player member arrays (two of each), the HUD
// and the menu screens (allocated from the selected heap), then the initial state: no players
// yet, camera/fog defaults, per-checkpoint tables cleared, and the global shortcuts
// (lbl_80404F64 = this, plus the subsystem pointers).
inline World::World(int a, LevelInfo* level) : f39c(a), info(level) {}
extern "C" World* fn_80064770(World* o, int a, LevelInfo* level)
{
    new (o) World(a, level);
    int heap = fn_801BA014(lbl_803A693C[0]);
    o->hud = new Hud;
    o->f3878 = 0;
    if (lbl_803C64B8[0] == 0x34 || lbl_803C64B8[0] == 0x42) o->f3878 = new SaveScreen2;
    o->f387c = new Menu2;
    o->f3880 = new Menu3;
    fn_801BA014(heap);
    o->f34 = 0;
    o->f3c = 1;
    o->f38 = 0;
    o->hud->f6cf28 = 0;
    o->hud->f6cf34 = 0;
    lbl_80404F64 = o;
    o->f38b8 = 2;
    o->f38cc = 0.7f;
    o->count = 0;
    o->nameCount = 0;
    o->f3898 = 0;
    o->f38b4 = 0;
    o->f38c0 = 0;
    o->f38c4 = 0;
    o->f38c8 = 0;
    o->f3d8 = 0;
    o->f3a4 = 0;
    o->f3a8 = 0;
    o->f3ac = 0;
    o->f3b0 = 0;
    unsigned i;
    for (i = 0; i < o->info->checkpoints; i++) {
        o->f389c[i] = 0.5f;
        for (int j = 0; j < 20; j++) {
            o->f74[i][j].Set(0.0f, 0.0f, 0.0f);
            o->f254[i][j] = 0.0f;
            o->f2f4[i][j] = 0;
        }
    }
    o->f28 = 0;
    o->f38ac = 0;
    o->f38b0 = 0;
    o->f40 = 0;
    o->f3888 = 0;
    o->f38dc = 0;
    o->f3b4 = 0;
    o->f3b8 = 0.0f;
    o->f3bc = 0.0f;
    o->f3c8 = 0.0f;
    o->f3cc = 0.0f;
    o->f3c4 = o->info->f2c;
    o->f3c0 = o->info->f28;
    o->f410.f11c = 0;
    o->f404 = 1.0f;
    o->f408 = 0.95f;
    o->f410.f120 = 0;
    o->f3fc = 1.0f;
    o->f400 = 0.95f;
    for (i = 0; i <= 1; i++) {
        o->players[i] = 0;
        o->f3e8[i] = 3;
    }
    for (i = 0; i <= 1; i++) {
        o->names[i] = 0;
        o->pos[i].Set((float)(i * 3), 0.0f, (float)(i * 3));
        o->yaw[i] = 0.0f;
    }
    lbl_80405774 = &o->f410;
    lbl_80405750 = &o->f534;
    lbl_80405754 = o->f534.query;
    lbl_80405780 = &o->f1638;
    lbl_8040577C = &o->f164c;
    lbl_8040572C = o->cams;
    lbl_804056B0 = &o->f3818;
    o->f38bc = 0;
    o->f2c = 0;
    o->f38f4 = 0;
    o->f38f8 = 0;
    o->f38fc = 0;
    lbl_80404F68 = o;
    o->f3818.f5c = 0;
    o->f3904 = 0;
    fn_80309170();
    return o;
}
