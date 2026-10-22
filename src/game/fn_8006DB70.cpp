#include "port/types.h"
// ppcdiff-sweep: args=a1 PPC_POKE=0x80404F64=0x92300000,0x923003d8=0 PPC_SEEDSTUB=1
// ppcdiff-sweep: args=a1 PPC_POKE=0x80404F64=0x92300000,0x923003d8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
void fn_802F8504(void);
void fn_802F8128(int, int, int, float);
void fn_8002E950(char*, int, float, float);
void fn_802F8F3C(int, int, int, int, char*, float, float, float, float, float, float, float);
void fn_8006E118(char*, float, float, float, float, float);
void fn_8006E0C8(char*);
}
struct Light { char pad[0xc]; S32 f0c; char pad2[4]; Light() { f0c = 0; } };
// Apply the lighting/fog preset for a scene mode: fog colour/range in the globals (+0x1bc8..),
// then one or two light records (single player only; owns its literals).
extern "C" void fn_8006DB70(int mode)
{
    fn_802F8504();
    char* g = lbl_80404F64;
    float zero = 0.0f;
    F(float, g, 0x1bd0) = zero;
    if (F(int, g, 0x3d8) > 1) return;
    char* p;
    switch (mode) {
    case 0:
        return;
    case 1:
        fn_802F8128(0x15, 0xf, 0, 0.5f);
        g = lbl_80404F64;
        F(unsigned, g, 0x1bd4) = 0xf0707083;
        F(unsigned, g, 0x1bd8) = 0x00707070;
        F(float, g, 0x1bcc) = 0.31f;
        F(float, g, 0x1bc8) = 0.15f;
        p = (char*)new Light;
        fn_8002E950(p, 1, 1.0f, 0.02f);
        fn_802F8F3C(0, 1, 1, 1, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.8f, 0.015f);
        fn_802F8F3C(1, 1, 1, 1, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        break;
    case 6:
        fn_802F8128(0x15, 0xf, 3, 0.5f);
        g = lbl_80404F64;
        F(unsigned, g, 0x1bd4) = 0x80808080;
        F(unsigned, g, 0x1bd8) = 0x00808080;
        F(float, g, 0x1bcc) = 0.3f;
        F(float, g, 0x1bc8) = 0.25f;
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.75f, 0.02f);
        fn_802F8F3C(0, 0, 1, 0, p, 0.46f, 0.5f, zero, 0.6f, zero, zero, zero);
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.6f, 0.015f);
        fn_802F8F3C(1, 0, 1, 0, p, 0.46f, 0.5f, zero, 0.6f, zero, zero, zero);
        break;
    case 5:
        fn_802F8128(0x15, 0xf, 0, 0.5f);
        g = lbl_80404F64;
        F(unsigned, g, 0x1bd4) = 0x80303030;
        F(unsigned, g, 0x1bd8) = 0x00808080;
        F(float, g, 0x1bcc) = 0.3f;
        F(float, g, 0x1bc8) = 0.2f;
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.75f, 0.02f);
        fn_802F8F3C(0, 1, 1, 0, p, 0.46f, 0.5f, zero, 0.6f, zero, zero, zero);
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.6f, 0.015f);
        fn_802F8F3C(1, 1, 1, 0, p, 0.46f, 0.5f, zero, 0.6f, zero, zero, zero);
        break;
    case 2:
        fn_802F8128(0x15, 0xf, 0, 0.85f);
        g = lbl_80404F64;
        F(unsigned, g, 0x1bd4) = 0xf0505050;
        F(unsigned, g, 0x1bd8) = 0x20808080;
        fn_8006E118(g, zero, zero, 0.15f, 0.3f, 2.0f);
        p = (char*)new Light;
        fn_8002E950(p, 1, 1.0f, 0.02f);
        fn_802F8F3C(0, 1, 1, 1, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.8f, 0.015f);
        fn_802F8F3C(1, 1, 1, 1, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        break;
    case 3:
        fn_802F8128(0x15, 0xf, 0, 0.85f);
        g = lbl_80404F64;
        F(unsigned, g, 0x1bd4) = 0x80502020;
        F(unsigned, g, 0x1bd8) = 0x20707070;
        F(float, g, 0x1bcc) = 0.31f;
        F(float, g, 0x1bc8) = 0.15f;
        p = (char*)new Light;
        fn_8002E950(p, 1, 1.0f, 0.02f);
        fn_802F8F3C(0, 1, 1, 1, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        p = (char*)new Light;
        fn_8002E950(p, 1, 0.8f, 0.015f);
        fn_802F8F3C(1, 1, 1, 1, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        break;
    case 4:
        fn_802F8128(0x15, 0xf, 4, 0.5f);
        g = lbl_80404F64;
        F(unsigned, g, 0x1bd4) = 0x80808080;
        F(unsigned, g, 0x1bd8) = 0x00808080;
        F(float, g, 0x1bcc) = 0.3f;
        F(float, g, 0x1bc8) = 0.15f;
        p = (char*)new Light;
        fn_8002E950(p, 0, 1.0f, 1.0f);
        fn_802F8F3C(0, 1, 1, 0, p, 0.46f, 0.5f, 0.1f, 0.4f, zero, zero, zero);
        break;
    }
    fn_8006E0C8(lbl_80404F64);
}
