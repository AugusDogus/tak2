#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Own { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void Q(); };
extern "C" {
extern TypeId lbl_803C5C8C[];
int fn_8023D0B8(void*);
void fn_8023D0C0(void*);
int fn_802A5FA4(void*, void*);
int fn_802A5D44(int);
int fn_802A6598(void*, int);
int fn_802A65C0(void*, int);
int fn_801D5F04(void*, int, int, int);
void fn_802A6400(void*, void*, int);
void fn_802A6700(void*, int, int, int, int);
}
extern "C" void fn_8023D11C(char* o, char* buf, int save)
{
    char* S = F(char*, o, 0x80);
    if (save) {
        F(Vec3f, buf, 0) = F(Vec3f, o, 0x34);
        F(Vec3f, buf, 0xc) = F(Vec3f, o, 0x64);
        F(Vec3f, buf, 0x18) = F(Vec3f, o, 0x70);
        for (int i = 0; i < 9; i++)
            F(float, buf, 0x24 + i * 4) = F(float, o, 0x40 + i * 4);
        F(float, buf, 0x48) = F(float, o, 0x114);
        F(int, buf, 0x4c) = F(int, o, 0x10c);
        F(int, buf, 0xec) = F(int, o, 0x90);
        unsigned fl = F(unsigned, buf, 0xf0);
        fl = (fl & 0x7fffffff) | (F(unsigned, o, 0x88) << 31);
        fl = (fl & ~0x40000000u) | ((F(unsigned, o, 0x8c) << 30) & 0x40000000u);
        fl = (fl & ~0x20000000u) | ((F(unsigned, o, 0x94) << 29) & 0x20000000u);
        F(unsigned, buf, 0xf0) = fl;
        F(int, buf, 0x50) = F(int, F(char*, o, 0x80), 0);
        F(int, buf, 0xe8) = 0;
        F(int, buf, 0xe4) = 0;
        char* r7 = F(char*, o, 0x28);
        if (r7) {
            if ((F(unsigned, r7, 0) & lbl_803C5C8C[0].mask) == lbl_803C5C8C[0].value)
                F(int, buf, 0xe8) = F(int, r7, 0x108);
        }
        for (int i = 0; i < 4; i++) {
            F(int, buf, 0xb4 + i * 4) = F(int, S, 0x178 + i * 4);
            F(int, buf, 0xc4 + i * 4) = F(int, S, 0x198 + i * 4);
            F(int, buf, 0xd4 + i * 4) = F(int, S, 0x188 + i * 4);
            F(int, buf, 0x5c + i * 0x14) = F(int, S, 0x110 + i * 0x14);
            F(unsigned short, buf, 0x5a + i * 0x14) = F(unsigned short, S, 0x10e + i * 0x14);
            F(unsigned short, buf, 0x58 + i * 0x14) = F(unsigned short, S, 0x10c + i * 0x14);
            F(unsigned short, buf, 0x56 + i * 0x14) = F(unsigned short, S, 0x10a + i * 0x14);
            F(unsigned short, buf, 0x54 + i * 0x14) = F(unsigned short, S, 0x108 + i * 0x14);
            F(int, buf, 0xa4 + i * 4) = F(int, S, 0x114 + i * 0x14);
        }
        char* S2 = F(char*, o, 0x80);
        int n = fn_8023D0B8(o);
        F(int, buf, 0xe4) = fn_802A5FA4(S2, buf + n);
    } else {
        F(Vec3f, o, 0x34) = F(Vec3f, buf, 0);
        F(Vec3f, o, 0x64) = F(Vec3f, buf, 0xc);
        F(Vec3f, o, 0x70) = F(Vec3f, buf, 0x18);
        for (int i = 0; i < 9; i++)
            F(float, o, 0x40 + i * 4) = F(float, buf, 0x24 + i * 4);
        F(float, o, 0x114) = F(float, buf, 0x48);
        F(int, o, 0x10c) = F(int, buf, 0x4c);
        F(int, o, 0x90) = F(int, buf, 0xec);
        F(unsigned, o, 0x88) = F(unsigned, buf, 0xf0) >> 31;
        F(unsigned, o, 0x8c) = (F(unsigned, buf, 0xf0) >> 30) & 1;
        F(unsigned, o, 0x94) = (F(unsigned, buf, 0xf0) >> 29) & 1;
        F(int, F(char*, o, 0x80), 0) = F(int, buf, 0x50);
        F(int, o, 0x28) = 0;
        if (F(int, buf, 0xe8))
            F(int, o, 0x28) = fn_802A5D44(F(int, buf, 0xe8));
        ((Own*)o)->Q();
        int r31 = -2;
        int r4 = fn_802A6598(F(char*, o, 0x80), 3);
        if (r4 != -1)
            r31 = fn_801D5F04(F(char*, o, 0x80), r4, F(int, o, 0x124), 0);
        if (r31 == -2) {
            char* Sx = F(char*, o, 0x80);
            int n = fn_8023D0B8(o);
            fn_802A6400(Sx, buf + n, F(int, buf, 0xe4));
            for (int k = 0; k < 4; k++) {
                F(int, S, 0x178 + k * 4) = F(int, buf, 0xb4 + k * 4);
                F(int, S, 0x198 + k * 4) = F(int, buf, 0xc4 + k * 4);
                int r6 = F(int, buf, 0xd4 + k * 4);
                F(int, S, 0x188 + k * 4) = r6;
                if (F(int, buf, 0xa4 + k * 4))
                    fn_802A6700(S, F(int, S, 0x178 + k * 4), F(int, S, 0x198 + k * 4), r6, -1);
                F(int, S, 0x110 + k * 0x14) = F(int, buf, 0x5c + k * 0x14);
                F(unsigned short, S, 0x10e + k * 0x14) = F(unsigned short, buf, 0x5a + k * 0x14);
                F(unsigned short, S, 0x10c + k * 0x14) = F(unsigned short, buf, 0x58 + k * 0x14);
                F(unsigned short, S, 0x10a + k * 0x14) = F(unsigned short, buf, 0x56 + k * 0x14);
                F(unsigned short, S, 0x108 + k * 0x14) = F(unsigned short, buf, 0x54 + k * 0x14);
            }
        }
        int r4b = fn_802A65C0(F(char*, o, 0x80), 3);
        if (r4b != -1)
            fn_801D5F04(F(char*, o, 0x80), r4b, F(int, o, 0x124), 1);
    }
    fn_8023D0C0(o);
}
