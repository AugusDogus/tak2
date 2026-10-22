#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern char lbl_80405F88[4];             // RNG
extern char lbl_80354E30[], lbl_8035BB18[];     // node names
char* fn_80099AD4(void*, int, Vec3f*, int);     // in a3=3   spawn debris object
void* fn_801BB8D8(int);                  // new
float fn_801CDFCC(S32* seed, float lo, float hi);
char* fn_8023B9F8(void*, const char*);   // find node
}
// Scatter nine debris objects (kind 0xd) around a creature's node (named by mode +0x824): a 3x3 grid two units
// apart with a common random shift of +-3 and a per-object jitter of +-1 (height -0.25..0.75), relative to the
// node's local position plus the creature's position.
extern "C" void fn_800D34A0(char* s)
{
    char* node;
    if (F(S32, s, 0x824) == 4) node = fn_8023B9F8(s, lbl_80354E30);
    else node = fn_8023B9F8(s, lbl_8035BB18);
    float bx = F(F32, node, 0x60), by = F(F32, node, 0x64), bz = F(F32, node, 0x68);
    float ox = fn_801CDFCC((S32*)lbl_80405F88, -3.0f, 3.0f);
    float oz = fn_801CDFCC((S32*)lbl_80405F88, -3.0f, 3.0f);
    for (int i = -3; i <= 2; i += 2) {
        for (int j = -3; j <= 2; j += 2) {
            float x = fn_801CDFCC((S32*)lbl_80405F88, -1.0f, 1.0f) + (float)i + ox;
            float y = fn_801CDFCC((S32*)lbl_80405F88, -0.25f, 0.75f);
            float z = fn_801CDFCC((S32*)lbl_80405F88, -1.0f, 1.0f) + (float)j + oz;
            PORT_TEMP0(Vec3f, p);
            p.x = x + bx + F(F32, s, 0x34);
            p.y = y + by + F(F32, s, 0x38);
            p.z = z + bz + F(F32, s, 0x3c);
            fn_80099AD4(fn_801BB8D8(0x648), 0xd, &p, F(S32, s, 0x408));
        }
    }
}
