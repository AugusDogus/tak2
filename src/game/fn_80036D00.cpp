#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=100.0 PPC_RET=fn_8003A998=1 PPC_RETSEQ=fn_80038374=1/0 PPC_POKE=a1+0x114=0,a1+0x20c=12
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=100.0 PPC_RET=fn_8003A998=1 PPC_RETSEQ=fn_80038374=1/1/0 PPC_POKE=a1+0x114=0,a1+0x20c=12
// ppcdiff-sweep: poke=a1+0x20c PPC_ARGS=a1=0x92500000,f1=100.0 PPC_RET=fn_8003A998=1,fn_80035030=0,fn_80038370=0,fn_80038374=0,fn_80038530=0,fn_80038620=0,fn_80039578=0,fn_80039688=0,fn_800399C8=0,fn_8003A02C=0,fn_8003A0A0=0,fn_8003A27C=0,fn_8003A328=0,fn_8018D04C=0,fn_80190C20=0,fn_801D5A28=0,fn_802174F8=0,fn_80217520=0,fn_80217548=0,fn_80217568=0,fn_8029AC10=0 PPC_POKE=a1+0x114=0
// ppcdiff-run: PPC_RET=fn_80038374=0
// ppcdiff-sweep: poke=a1+0x20c PPC_POKE=a1+0x114=0 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A02C=1,fn_8003A0A0=1
// ppcdiff-sweep: poke=a1+0x20c PPC_POKE=a1+0x114=0 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A02C=1,fn_8003A0A0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=4 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=0 PPC_ARGS=f1=1.0 PPC_RET=fn_8003A998=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8034BB20[];     // 13.8 (film half-height)
extern char lbl_8034BB14[];            // "soundtest"
extern F32 lbl_80406F8C;             // radians -> degrees
int fn_8003A998(char*);
int fn_80038374(char*, int, int, int); // read next token of the given kind
int fn_8003A02C(char*);
int fn_8003A0A0(char*);
int fn_8003A27C(char*);
int fn_8003A328(char*);
void fn_80039578(char*, int);
char* fn_801D5A28(const char*);        // find object by name
int fn_80038620(char*);
int fn_80190C20(const char*, const char*);   // strcmp
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80035030(char*, void*, int);
void fn_80039688(char*, float);
void fn_800399C8(char*);
float fn_8018D04C(float);              // atanf
char* fn_8029AC10(int);                // camera
void fn_80217548(void*, const Vec3f&);
void fn_80217520(void*, void*);
void fn_80217568(void*, const Vec3f&);
void fn_802174F8(void*, const Vec3f&);
}
struct Lens {
    F32 pad[2];
    F32 fov;                      // +0x08
    F32 aspect;                   // +0x0c
    char pad2[0x58];
    S32 dirty;                      // +0x68
    char pad3[0x1c];
    S32 dirty2;                     // +0x88
    void SetFov(float v) {
        if (fov != v) {
            fov = v;
            dirty2 = 1;
            dirty = 1;
        }
    }
    void SetAspect(float v) {
        if (aspect != v) {
            aspect = v;
            dirty2 = 1;
            dirty = 1;
        }
    }
};
struct Rec {
    S32 kind;
    char pad[0x38];
};
struct Mtx44 {
    F32 m[4][4];
    Vec3f Up() const { return Vec3f(m[1][0], m[1][1], m[1][2]); }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};

static inline void SetFar(char* p, float v) { F(F32, F(GP(char), p, 0x30), 0x18) = v; }
static inline void SetNear(char* p, float v) { F(F32, F(GP(char), p, 0x30), 0x14) = v; }

// Command type 4 (camera) per-frame update: run the due script commands (lens, target, ...),
// update the sub-records, then set the camera lens from the focal length and the view from
// the command's transform (looking at the target object if there is one).
extern "C" int fn_80036D00(char* p, float t) {
    while (F(F32, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(S32, p, 0x20c)) {
        case 0:
            if (!fn_8003A02C(p)) return 0;
            fn_80039578(p, 1);
            break;
        case 1:
            if (!fn_80038374(p, 0xa, -1, -1)) return 0;
            SetFar(p, F(F32, p, 0x1a4));
            break;
        case 2:
            if (!fn_80038374(p, 0xb, -1, -1)) return 0;
            SetNear(p, F(F32, p, 0x1a4));
            break;
        case 4: {
            if (!fn_80038374(p, 0x12, -1, -1)) return 0;
            char* o = fn_801D5A28(p + 0x1a8);
            F(GP(char), p, 0x28) = o;
            if (o) F(S32, F(GP(char), p, 0x30), 0x20) = F(S32, o, 0x80);
            break;
        }
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            fn_80039578(p, 2);
            break;
        case 6:
            if (!fn_8003A27C(p)) return 0;
            break;
        case 8:
            if (!fn_8003A328(p)) return 0;
            break;
        case 12:
            if (!fn_80038374(p, 0x1f, -1, -1)) return 0;
            F(F32, p, 0xbc) = F(F32, p, 0x1a4);
            if (!fn_80038374(p, 0x20, -1, -1)) return 0;
            F(F32, p, 0xc0) = F(F32, p, 0x1a4);
            if (!fn_80038374(p, 0x21, -1, -1)) return 0;
            F(F32, p, 0xc4) = F(F32, p, 0x1a4);
            if (!fn_80038620(p)) return 0;
            if (!fn_80190C20(F(GP(char), p, 0x8) + 0x20, lbl_8034BB14)) F(U32, p, 0x130) &= ~0x0400000c;
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    if (F(U32, F(GP(char), p, 0x8), 0x4c) & 0x200000) {
        for (int i = 0; i < F(S32, p, 0x21c); i++) {
            switch (F(GP(Rec), p, 0x214)[i].kind) {
            case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 12:
                fn_80035030(p, &F(GP(Rec), p, 0x214)[i], 0);
            }
        }
    }
    fn_80039688(p, t);
    fn_800399C8(p);
    float fov = fn_8018D04C(F(F32, p, 0xc0) * lbl_8034BB20[0] / F(F32, p, 0xbc));
    fov = fov + fov;
    ((Lens*)(fn_8029AC10(0) + 0xc))->SetFov(fov * lbl_80406F8C);
    ((Lens*)(fn_8029AC10(0) + 0xc))->SetAspect(F(F32, p, 0xc4) / F(F32, p, 0xc0));
    if (F(U32, p, 0x130) & 2) {
        { void* cam = F(GP(void), p, 0x34); PORT_TEMP(Vec3f, pos)(F(Mtx44, p, 0xd4).Pos()); fn_80217548(cam, pos); }   // the temporaries are read by game code: guest memory on the host
        char* o = F(GP(char), p, 0x28);
        if (o) {
            fn_80217520(F(GP(void), p, 0x34), o + 0x34);
        } else {
            { void* cam = F(GP(void), p, 0x34); PORT_TEMP(Vec3f, up)(F(Mtx44, p, 0xd4).Up()); fn_80217568(cam, up); }
            { void* cam = F(GP(void), p, 0x34); PORT_TEMP(Vec3f, fwd)(F(Mtx44, p, 0xd4).Fwd()); fn_802174F8(cam, fwd); }
        }
    }
    return 1;
}
