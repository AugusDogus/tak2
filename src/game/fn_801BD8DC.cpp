#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Mgr {
    virtual void s0(); virtual void s1();
    virtual void Add(char*);               // +0x18
    virtual void s3(); virtual void s4();
    virtual void Update(char*);            // +0x30
};
extern "C" {
extern const F32 lbl_8037A1F8[];       // 1.0
extern const F32 lbl_8037A1FC[];       // 0.0
void memset(void*, int, int);
void fn_80277234(char*);
}

// Initialise a model node n with data block d under manager m (optionally zeroed first): flags,
// owner, scale 1, registered with m, identity transform, then m->Update.
extern "C" int fn_801BD8DC(Mgr* m, char* n, char* d, int clear)
{
    if (clear) {
        memset(n, 0, 0xb0);
        memset(d, 0, 0x40);
    }
    F(short, n, 2) = 0;
    F(unsigned char, n, 1) |= 0x20;
    F(char*, n, 0x94) = d;
    F(Mgr*, n, 0x78) = m;
    F(int, d, 0) = 0;
    F(float, n, 0x8c) = lbl_8037A1F8[0];
    F(unsigned short, n, 2) |= 8;
    m->Add(n);
    fn_80277234(n);
    F(int, F(char*, n, 0x94), 0x14) = 0;
    F(int, F(char*, n, 0x94), 0x18) = 0;
    for (int i = 0; i < 2; i++) {
        S32* b = (S32*)(F(char*, n, 0x94) + 4);
        b[i] = 0;
    }
    F32* t = (F32*)(n + 0x10);
    float one = lbl_8037A1F8[0], zero = lbl_8037A1FC[0];
    t[0] = one; t[15] = one; t[14] = zero;
    t[1] = zero; t[2] = zero; t[3] = zero; t[4] = zero;
    t[5] = one; t[6] = zero; t[7] = zero; t[8] = zero; t[9] = zero;
    t[10] = one; t[11] = zero; t[12] = zero; t[13] = zero;
    m->Update(n);
    return 1;
}
