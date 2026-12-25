#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct M3 {
    F32 m[9];
    void Identity() { m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f; }
};
struct Entry { U8 pad0[0xc]; S32 v; Entry() {} };
struct View;
extern "C" {
void fn_80187EE8(View*, float, float, float, float, float);
void fn_80187F20(View*, float, float, int, float);
void fn_80187F40(View*, int, float, float, float);
void fn_80187FB8(View*, float, float, float);
void fn_80187E80(View*, float);
void fn_80187ED0(View*, int);
void fn_80187ED8(View*, int);
void fn_80187EE0(View*, int);
void fn_80187E24(View*);
}
struct View {
    U8 pad00[0x48];
    S32 unk48;
    V3 offset;          // 0x4c
    M3 basis;           // 0x58
    U8 pad7c[0x1b0];
    S32 unk22c;
    U8 pad230[0x10];
    Entry entries[100]; // 0x240
    // Zero offset, identity basis, then the default projection / range / clip / fog settings.
    View()
    {
        unk48 = 0;
        offset.Set(0.0f, 0.0f, 0.0f);
        basis.Identity();
        fn_80187EE8(this, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f);
        fn_80187F20(this, 1.0f, 1.0f, 0, 0.0f);
        fn_80187F40(this, 0, 0.0f, 2.0f, 1.0f);
        fn_80187FB8(this, -1.0f, 1.0f, -1.0f);
        fn_80187E80(this, 0.0f);
        fn_80187ED0(this, 0);
        fn_80187ED8(this, 0);
        fn_80187EE0(this, 0);
        fn_80187E24(this);
        unk22c = 0;
    }
};
struct ViewHolder {
    S32 unk0;
    View view;
    ViewHolder() {}
};
inline void* operator new(unsigned, void* p) { return p; }

// ppcdiff-run: PPC_ARGS=a1=0x92000000
extern "C" void* fn_80184254(void* o) { return new (o) ViewHolder; }
