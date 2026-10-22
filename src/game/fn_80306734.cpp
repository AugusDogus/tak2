// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=2,0x92100054=0,0x921000a4=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0xfffffffe PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=1,0x92100054=2,0x921000a4=0 PPC_RET=fn_8030C594=0x1000
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=0,0x92100054=0,0x921000a4=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=1,0x92100054=1,0x921000a4=1 PPC_RET=fn_8030C594=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_804060DC;               // effect renderer (+0 -> {emitter array, count})
void* fn_801BB8D8(int);                  // new
float fn_8020CA60(void);                 // random 0..1
void fn_802FFFB0(char* emitter, char* particle);
char* fn_803040FC(void* mem, int type, Vec3f* at, U32 w, float scale, float a, float b, float c, float d, float sx, float sy, float sz,
                  float e, float f, float gx, float gy, float h, float i, float j);   // in a3=3f   (particle constructor)
int fn_8030C594(void);                   // rand
}
// Spawns the three layers of a burst effect (s -> config: 0x50-byte layer records with a count at +4) at `pos`,
// into emitter `idx` (taken modulo the renderer's emitter count): each particle starts at pos + a random offset in
// x/z (within the layer's spread +8, random signs) + dir * the layer's speed (+0x38), built from the layer's
// parameters with two size pairs scaled by +0xc.
extern "C" void fn_80306734(char* s, int idx, Vec3f* pos, Vec3f* dir)
{
    char* g = F(GP(char), lbl_804060DC, 0);
    int n = F(S32, g, 4);
    if (idx < 0) {
        do
            idx += n;
        while (idx < 0);
    }
    char* data = F(GP(char), g, 0);
    if (!(idx < n)) {
        do
            idx -= n;
        while (idx >= n);
    }
    char* emitter = F(GP(char), data, idx * 4);
    for (int layer = 0; layer <= 2; layer++) {
        int lo = layer * 0x50;
        int cnt = F(S32, F(GP(char), s, 0) + 4, lo);
        if (cnt == 0)
            continue;
        for (int i = 0; i < cnt;) {
            float a = fn_8020CA60();
            float b = fn_8020CA60();
            float sp = F(F32, F(GP(char), s, 0) + 8, lo);
            sp = sp + sp;
            float oz = (b - 0.5f) * sp;
            float ox = (a - 0.5f) * sp;
            if (fn_8030C594() & 0x1000)
                ox = -ox;
            if (fn_8030C594() & 0x1000)
                oz = -oz;
            i++;
            float speed = F(F32, F(GP(char), s, 0) + 0x38, lo);
            float vx = dir->x * speed, vz = dir->z * speed;
            PORT_TEMP(Vec3f, at)(pos->x + ox + vx, pos->y, pos->z + oz + vz);
            void* mem = fn_801BB8D8(0x9c);
            char* L = F(GP(char), s, 0) + lo;
            float sc = F(F32, L, 0xc);
            char* p = fn_803040FC(mem, F(U16, L, 2), &at, F(U32, L, 0x3c), sc, F(F32, L, 0x40), F(F32, L, 0x44), F(F32, L, 0x48), F(F32, L, 0x4c),
                                  F(F32, L, 0x10) * sc, F(F32, L, 0x14) * sc, F(F32, L, 0x18),
                                  F(F32, L, 0x1c), F(F32, L, 0x20), F(F32, L, 0x24) * sc, F(F32, L, 0x28) * sc, F(F32, L, 0x2c), F(F32, L, 0x30), F(F32, L, 0x34));
            fn_802FFFB0(emitter, p);
            cnt = F(S32, F(GP(char), s, 0) + 4, lo);
        }
    }
}
