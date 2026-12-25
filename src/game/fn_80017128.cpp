#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
struct CamMode {
    char pad[0xc];
    virtual void Id_pad0();
    virtual void Id_pad1();
    virtual void Id_pad2();
    virtual void Id_pad3();
    virtual int Id();                    // vtable +0x28
};
struct CamCtl {                          // camera +0x70
    char pad[0x10];
    GP(CamMode) mode;
    int ModeId() {
        int id;
        if (!mode) id = 0;
        else id = mode->Id();
        return id;
    }
};
extern "C" {
extern GP(char) lbl_8040572C;              // camera
extern GP(char) lbl_80404F64;              // game globals
extern S32 lbl_80405B58;                // camera mode saved before the cut-scene camera
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_802AB73C(void*, void*, S32*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
int fn_80214620(void*, int);            // switch camera mode
void fn_80215158(void*, float);         // set blend time
void fn_800FF848(void*, const char*);
float fn_8026BB1C(void*);               // path length
void fn_80066AC8(void*, int);
int fn_8013D230(void*);
}
struct V3 { F32 x, y, z; };
static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}
static inline void Snap(char* cam) {
    F(F32, cam, 0x8c) = F(F32, cam, 0x88);
    F(V3, cam, 0x94) = F(V3, cam, 0x40);
    Copy9(&F(F32, cam, 0xa0), &F(F32, cam, 0x4c));
}
static inline CamCtl* Ctl(char* cam) { return (CamCtl*)(cam + 0x70); }
struct Player {
    char p0[0x32c];
    S32 state;
    char p1[0x40c - 0x330];
    GP(void) items[1];                   // by state
    void* Item() { return items[state]; }
};
struct Game {
    char p0[0x3dc];
    GP(Player) players[2];
    U32 count;
    Player* Get(unsigned i) { return i < count ? players[i] : 0; }
};

// Script (on, obj1, obj2, time, path name, blend): on == 1 switches to the scripted path
// camera (mode 0xb) following path name over time (negative time = speed), looking at the
// two objects; otherwise restores the saved camera mode with the given blend.
extern "C" void fn_80017128(char* a, void* b) {
    char* t1 = 0;
    int on = fn_802AB650(a, b) == 1;
    char* o1 = fn_801D5FBC(a, b, 1);
    char* t2 = 0;
    char* o2 = fn_801D5FBC(a, b, 1);
    float time = fn_802AB6B8(a, b);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    float blend = fn_802AB6B8(a, b);
    if (o1) t1 = F(GP(char), o1, 0x80);
    if (o2) t2 = F(GP(char), o2, 0x80);
    char* cam = lbl_8040572C;
    if (on && lbl_80405B58 != 0xb) {
        if (Ctl(cam)->ModeId() != 0xb) {
            CamCtl* ctl = Ctl(cam);
            lbl_80405B58 = ctl->ModeId();
            if (((Game*)lbl_80404F64)->Get(0)->state == 0xb) {
                if (fn_8013D230(((Game*)lbl_80404F64)->Get(0)->Item()) == 0xd) lbl_80405B58 = 0xa;
            }
            fn_80215158(cam, 1.0f);
            if (fn_80214620(ctl, 0xb)) Snap(cam);
            char* m = F(GP(char), ctl, 0x10);
            fn_800FF848(m, name);
            F(GP(char), m, 0x20) = t1;
            F(GP(char), m, 0x24) = t2;
            if (!(time >= 0.0f)) time = fn_8026BB1C(F(GP(void), m, 0x40)) / -time;
            F(F32, m, 0x14) = time;
            fn_80066AC8(lbl_80404F64, 0);
            F(S32, lbl_80404F64, 0x38dc) = 1;
        }
    } else {
        if (!(blend > 0.0f)) {
            fn_80215158(cam, 0.01f);
        } else {
            F(S32, cam, 0x84) = 1;
            F(S32, cam, 0x90) = 1;
            fn_80215158(cam, blend);
        }
        if (fn_80214620(cam + 0x70, lbl_80405B58)) Snap(cam);
        char* g = lbl_80404F64;
        F(S32, g, 0x38dc) = 0;
        fn_80066AC8(g, 1);
    }
    if (own && name) delete[] name;
}
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8013D230=0xd,fn_80214620=1 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x9250032c=0xb PPC_VRET=5 PPC_RETFSEQ=fn_802AB6B8=-2.0/1.0 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8013D230=0x5,fn_80214620=0 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x9250032c=0xb PPC_VRET=5 PPC_RETFSEQ=fn_802AB6B8=2.0/1.0 PPC_AFTER=fn_802AB73C:a3+0=0
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_80214620=1 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x9250032c=0x3 PPC_VRET=5 PPC_RETFSEQ=fn_802AB6B8=-2.0/1.0
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x9250032c=0x3 PPC_VRET=0xb
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80405B58=0xb PPC_RETFSEQ=fn_802AB6B8=1.0/0.0
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_80214620=1 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0 PPC_AFTER=fn_802AB73C:a3+0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_80214620=0,fn_802AB73C=0 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_80214620=1,fn_802AB650=0,fn_801D5FBC=0 PPC_POKE=0x80405B58=3,0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0 PPC_AFTER=fn_802AB73C:a3+0=0
