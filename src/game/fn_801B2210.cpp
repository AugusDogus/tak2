#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/m9.h"
extern "C" { int fn_802524A4(char*, char*, int); int fn_801B21D4(void*); }
// Save (save != 0) or restore the dynamic state of a body to/from a flat buffer.
extern "C" int fn_801B2210(char* p, char* buf, int save) {
    buf += fn_802524A4(p, buf, save);
    if (save) {
        F(float, buf, 0x0) = F(float, p, 0x19c);
        F(float, buf, 0x4) = F(float, p, 0x1a0);
        F(float, buf, 0x8) = F(float, p, 0x340);
        F(Vec3f, buf, 0xc) = F(Vec3f, p, 0x1ec);
        F(Vec3f, buf, 0x18) = F(Vec3f, p, 0x21c);
        F(Vec3f, buf, 0x24) = F(Vec3f, p, 0x24c);
        F(Vec3f, buf, 0x30) = F(Vec3f, p, 0x258);
        F(Vec3f, buf, 0x3c) = F(Vec3f, p, 0x2ac);
        F(Vec3f, buf, 0x48) = F(Vec3f, p, 0x2dc);
        F(Vec3f, buf, 0x54) = F(Vec3f, p, 0x30c);
        F(Vec3f, buf, 0x60) = F(Vec3f, p, 0x318);
        F(Vec3f, buf, 0x6c) = F(Vec3f, p, 0x324);
        F(Vec3f, buf, 0x78) = F(Vec3f, p, 0x330);
        Cp(&F(M9, buf, 0x84), &F(M9, p, 0x1a4));
        Cp(&F(M9, buf, 0xa8), &F(M9, p, 0x1c8));
        Cp(&F(M9, buf, 0xcc), &F(M9, p, 0x1f8));
        Cp(&F(M9, buf, 0xf0), &F(M9, p, 0x228));
        Cp(&F(M9, buf, 0x114), &F(M9, p, 0x2b8));
        Cp(&F(M9, buf, 0x138), &F(M9, p, 0x2e8));
        F(int, buf, 0x15c) = F(int, p, 0x344);
    } else {
        F(float, p, 0x19c) = F(float, buf, 0x0);
        F(float, p, 0x1a0) = F(float, buf, 0x4);
        F(float, p, 0x340) = F(float, buf, 0x8);
        F(Vec3f, p, 0x1ec) = F(Vec3f, buf, 0xc);
        F(Vec3f, p, 0x21c) = F(Vec3f, buf, 0x18);
        F(Vec3f, p, 0x24c) = F(Vec3f, buf, 0x24);
        F(Vec3f, p, 0x258) = F(Vec3f, buf, 0x30);
        F(Vec3f, p, 0x2ac) = F(Vec3f, buf, 0x3c);
        F(Vec3f, p, 0x2dc) = F(Vec3f, buf, 0x48);
        F(Vec3f, p, 0x30c) = F(Vec3f, buf, 0x54);
        F(Vec3f, p, 0x318) = F(Vec3f, buf, 0x60);
        F(Vec3f, p, 0x324) = F(Vec3f, buf, 0x6c);
        F(Vec3f, p, 0x330) = F(Vec3f, buf, 0x78);
        Cp(&F(M9, p, 0x1a4), &F(M9, buf, 0x84));
        Cp(&F(M9, p, 0x1c8), &F(M9, buf, 0xa8));
        Cp(&F(M9, p, 0x1f8), &F(M9, buf, 0xcc));
        Cp(&F(M9, p, 0x228), &F(M9, buf, 0xf0));
        Cp(&F(M9, p, 0x2b8), &F(M9, buf, 0x114));
        Cp(&F(M9, p, 0x2e8), &F(M9, buf, 0x138));
        F(int, p, 0x344) = F(int, buf, 0x15c);
    }
    return fn_801B21D4(p);
}
