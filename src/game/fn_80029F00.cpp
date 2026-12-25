#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset

void fn_800FA600(char*, Vec3f*, float, int);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct Look {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual Vec3f Point(const Vec3f& off);   // +0x40
};
struct Mode {
    char pad[0xc];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual int Id();                    // +0x28
};

static inline void Normalize(Vec3f& v) {
    float l = v.Length();
    v *= 1.0f / l;
}
struct Modes {                           // camera +0x70
    char pad[0x10];
    GP(Mode) cur;                        // +0x10
    int CurId() const { int id; if (!cur) id = 0; else id = cur->Id(); return id; }
};

// Script (x, dy, z): like fn_80029C80 but the mirrored point is pulled to a fixed distance
// from (x, z); if the camera is already in look-at mode, also blend mode 10 toward it.
extern "C" void fn_80029F00(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float dy = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    char* p = Player0();
    char* cam = F(char*, p, 0x5bc4);
    Vec3f v(0.0f, 0.0f, 0.0f);
    Vec3f* pv = &v;
    v = ((Look*)(p + 0x190))->Point(*pv);
    Vec3f m(x, pv->y, z);
    Vec3f c(x, pv->y, z);
    m = *pv - m;
    Normalize(m);
    m *= 11.0f;
    Vec3f r = c - m;
    v = r;
    pv->y += dy;
    char* look = fn_8021467C(cam + 0x70, 6);
    fn_80102178(look, p);
    fn_80102158(look, pv);
    if (((Modes*)(cam + 0x70))->CurId() == 6) {
        char* n = fn_8021467C(cam + 0x70, 10);
        F(Vec3f, n, 0x30) = v;
        fn_800FA600(n, &r, 0.0f, 1);
    }
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92505bc4=0x92700000,0x92700080=0x92710000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0/3.0 PPC_RET=fn_8021467C=0x92800000 PPC_VRET=6
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92505bc4=0x92700000,0x92700080=0x92710000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0/3.0 PPC_RET=fn_8021467C=0x92800000 PPC_VRET=3
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92505bc4=0x92700000,0x92700080=0x92710000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0/3.0 PPC_RET=fn_8021467C=0x92800000,0x92700080=0 PPC_VRET=6
