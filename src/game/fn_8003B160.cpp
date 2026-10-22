#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
struct LightMgr {
    char pad[0x30];
    S32 enabled;                    // +0x30
    S32 pad2;
    S32 ambient;                    // +0x38
    bool AmbientOn() {
        bool r = false;
        if (enabled && ambient) r = true;
        return r;
    }
};
struct Spawned {
    char pad[0xc];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Id();               // vtable +0x28
};
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_8040572C;              // spawn point table (0xe0-byte entries)
extern LightMgr lbl_803D617C;
extern char lbl_8034BB90[];             // ""
extern char lbl_8034BD74[];             // "cutscene.cut"
extern char lbl_8034BD84[];             // "1000"
extern char lbl_8034BD8C[];             // "GSJibFrg"
extern F32 lbl_8034BD98[];      // 1.0
extern F32 lbl_8034BD9C[];      // 0.0
extern const F32 lbl_8034BDA0[];      // 2.8
extern S32 lbl_80404E74;
extern S32 lbl_80405684;
extern S32 lbl_803D52A4[];
int fn_801B914C(void*, int, int, int, S32*);  // file loaded?
void fn_801B91B0(void*, int);           // release file request
void fn_80273A2C(void);
void fn_802739E4(int);
void* fn_80273BEC(const char*, void*, void*, int, int, int);   // load resource group
void fn_80273A54(void);
void* fn_8021467C(void*, int);
Vec3f* fn_80217598(void*);
char* fn_8029AC10(int);                 // camera
int fn_8013D230(void*);                 // state id
int fn_80274F60(int, const char*, void*, S32*);
void fn_8003AAE8(void);                 // collect curve libraries
void fn_802752B8(int);
int fn_8003B6A0(char*);
void fn_8003B564(char*, int);
int fn_8029989C(int);
int fn_80299838(int);
void fn_8003C25C(char*);
int fn_80190C20(const char*, const char*);   // strcmp
}
static inline char* PlayerOf(char* g, unsigned i) {
    Globals* G = (Globals*)g;
    return i < G->count ? G->players[i] : 0;
}

static inline int State(char* q) {
    return fn_8013D230(((GP(void)*)(q + 0x40c))[F(S32, q, 0x32c)]);
}

// Finish starting a cutscene once its file is loaded: register the script resources, save
// the camera/player state it will change, set up audio and the script; 0 on failure.
extern "C" int fn_8003B160(char* p) {
    int size;
    if (!fn_801B914C(F(GP(void), p, 0x0), 0, 0, 0, &size)) return 0;
    F(U32, p, 0x4c) &= ~0x400;
    fn_801B91B0(F(GP(void), p, 0x0), 0);
    F(GP(void), p, 0x0) = 0;
    fn_80273A2C();
    fn_802739E4(4);
    F(GP(void), p, 0x40) = fn_80273BEC(lbl_8034BD74, F(GP(void), p, 0x4), F(GP(void), p, 0x8), 0, 0, 0);
    fn_80273A54();
    if (!F(GP(void), p, 0x40)) goto fail;
    F(GP(void), p, 0x4) = 0;
    F(S8, p, 0x80) = lbl_8034BB90[0];
    if (lbl_803D617C.AmbientOn()) F(U32, p, 0x4c) |= 0x200;
    if (!(F(U32, p, 0x4c) & 0x21000)) {
        Spawned* s = F(GP(Spawned), F(S32, p, 0x64) * 0xe0 + lbl_8040572C, 0x80);
        int id;
        if (s) id = s->Id();
        else id = 0;
        F(S32, p, 0x68) = id;
        F(Vec3f, p, 0x6c) = *fn_80217598(fn_8021467C(F(S32, p, 0x64) * 0xe0 + lbl_8040572C + 0x70, 4));
        F(F32, p, 0x78) = F(F32, fn_8029AC10(0), 0x14);
        F(F32, p, 0x7c) = F(F32, fn_8029AC10(0), 0x18);
    }
    {
        char* g = lbl_80404F64;
        F(U32, p, 0x4c) &= ~0x20000;
        F(Vec3f, p, 0xac) = F(Vec3f, PlayerOf(g, 0), 0x34);
        F(F32, p, 0xb8) = F(F32, PlayerOf(g, 0), 0x36c);
        F32* m = &F(F32, p, 0xbc);
        float one = lbl_8034BD98[0];
        m[0] = one;
        float zero = lbl_8034BD9C[0];
        m[1] = zero;
        m[2] = zero;
        m[3] = zero;
        m[4] = zero;
        m[5] = one;
        m[6] = zero;
        m[7] = zero;
        m[8] = zero;
        m[9] = zero;
        m[10] = one;
        m[11] = zero;
        m[12] = zero;
        m[13] = zero;
        m[14] = zero;
        m[15] = one;
        if (F(S32, PlayerOf(g, 0), 0x32c) == 0xb && State(PlayerOf(g, 0)) == 0xd) {
            F(S32, p, 0x68) = 10;
            F(U32, p, 0x4c) |= 0x40000;
        }
    }
    {
        int unused;
        F(S32, p, 0xc) = fn_80274F60(0x403, lbl_8034BD84, F(GP(void), p, 0x40), &unused);
    }
    if (fn_80274F60(0x100, lbl_8034BD84, F(GP(void), p, 0x40), 0)) lbl_80404E74 = F(S32, p, 0x40);
    fn_8003AAE8();
    if (F(U32, p, 0x4c) & 0x2000) {
        fn_802752B8(1);
        lbl_80405684 = 1;
    }
    if (!fn_8003B6A0(p)) {
    fail:
        fn_8003B564(p, 1);
        return 0;
    }
    fn_802752B8(0);
    lbl_803D52A4[0] = 100000;
    lbl_80405684 = 0;
    if (fn_8029989C(0) || fn_80299838(0)) F(U32, p, 0x4c) |= 1;
    if ((F(U32, p, 0x4c) & 1) && !fn_8029989C(0) && !fn_80299838(0)) {
        fn_8003C25C(p);
        F(U32, p, 0x4c) |= 4;
    }
    F(F32, p, 0x1c) = F(F32, p, 0x14);
    if (!fn_80190C20(p + 0x20, lbl_8034BD8C)) F(F32, p, 0x1c) = lbl_8034BDA0[0];
    return 1;
}
