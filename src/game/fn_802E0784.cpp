#include "port/types.h"
extern "C" {
extern char lbl_8038B490[];
int fn_802C0BCC(void*);
int ProcModel__Construct(void*);
int ProcModel__AllocateGeometry(void*, int);
void* memset(void*, int, unsigned);
}
inline void* operator new(unsigned, void* p) { return p; }
struct Wave {
    S32 mode;
    F32 f4, f8;
    GP(void) noise;
    S32 i10;
};
struct Layer {
    char pad[0x10];
    Wave a, b;
    char pad38[0x60 - 0x38];
};
struct MatRef { S32 v; MatRef() { fn_802C0BCC(this); } };
struct Material { char d[0x1c]; Material() { ProcModel__Construct(this); } };
struct Base { GP(char) vt; Base() { vt = lbl_8038B490; } };
struct Decal : Base {
    char pad4[0x40 - 4];
    S32 i40, i44;
    char pad48[0x8c - 0x48];
    S32 i8c, i90;
    char pad94[0xac - 0x94];
    MatRef ref;
    Material mat;
    S32 icc, id0;
    F32 fd4, fd8, fdc;
    Wave w0, w1, w2;
    S32 i11c, i120;
    Layer layers[6];
    S32 i364, i368, i36c, i370, i374;
    char pad378[0x394 - 0x378];
    S32 i394;
    F32 f398, f39c, f3a0;
    char pad3a4[0x3ac - 0x3a4];
    S32 i3ac;
    Decal();
};
inline Decal::Decal() {
    w0.noise = 0;
    w0.mode = 0;
    w1.noise = 0;
    w1.mode = 0;
    w2.noise = 0;
    w2.mode = 0;
    Layer* l = layers;
    for (int i = 0; i < 6; i++, l++) {
        l->a.noise = 0;
        l->a.mode = 0;
        l->b.noise = 0;
        l->b.mode = 0;
    }
    float zero = 0.0f;
    i90 = 0;
    i8c = 0;
    icc = 0;
    i11c = 0;
    i120 = 0;
    fd4 = zero;
    fd8 = zero;
    fdc = zero;
    i370 = 0;
    id0 = 0;
    i368 = 0;
    i364 = 0;
    f3a0 = zero;
    f39c = zero;
    i36c = 0;
    f398 = zero;
    for (int i = 0; i < 6; i++) memset(&layers[i], 0, sizeof(Layer));
    i374 = 0;
    ProcModel__AllocateGeometry(&mat, 0);
    i40 = -1;
    i394 = 0;
    i44 = 0;
    i3ac = 0;
}
extern "C" void* fn_802E0784(void* o) { return new (o) Decal; }
