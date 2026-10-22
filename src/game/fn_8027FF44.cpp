#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383408[];
extern const F32 lbl_8038340C[];
void fn_801BDB9C(float, char*, int);
void fn_801BE82C(float, float, char*, char*, char*, int);
void fn_801BDA74(char*, char*, int);
}
struct In { S32 a; S32 idx; };
extern "C" void fn_8027FF44(char* o)
{
    unsigned i = 0;
    char* m = F(char*, o, 4);
    if (i < F(unsigned short, m, 0x28)) {
        int off = 0;
        int off2 = 0;
        do {
            char* v = F(char*, o, 0xc) + off;
            if (F(int, v, 0x20)) {
                In* n = *(GP(In)*)((char*)F(char*, o, 0xc) + off);
                char* d = *(GP(char)*)n;
                char* t = F(char*, d, 0);
                fn_801BDB9C(lbl_80383408[0], F(char*, t, 0x2c) + n->idx * F(int, t, 0x24), 4);
            } else {
                char* b = F(char*, F(char*, o, 4), 4) + off2;
                if (F(unsigned char, b, 0x19) & 2) {
                    In* n = *(GP(In)*)((char*)F(char*, o, 0xc) + off);
                    char* d = *(GP(char)*)n;
                    char* t = F(char*, d, 0);
                    fn_801BDB9C(lbl_80383408[0], F(char*, t, 0x2c) + n->idx * F(int, t, 0x24), 0);
                }
            }
            i++;
            off2 += 0x1c;
            off += 0x24;
        } while (i < F(unsigned short, F(char*, o, 4), 0x28));
    }
    m = F(char*, o, 4);
    i = 0;
    if (i < F(unsigned short, m, 0x2c)) {
        int off = 0;
        do {
            char* tb = F(char*, m, 0xc);
            char* base = F(char*, o, 0xc);
            unsigned short a = F(unsigned short, tb, off);
            unsigned short b = F(unsigned short, tb + off, 2);
            unsigned short c = F(unsigned short, tb + off, 4);
            i++;
            off += 6;
            fn_801BE82C(lbl_80383408[0], lbl_8038340C[0], base + a * 0x24 + 4, base + b * 0x24 + 4, base + c * 0x24 + 4, 6);
            m = F(char*, o, 4);
        } while (i < F(unsigned short, m, 0x2c));
    }
    m = F(char*, o, 4);
    i = 0;
    if (i < F(unsigned short, m, 0x2e)) {
        int off = 0;
        do {
            char* tb = F(char*, m, 0x10);
            char* base = F(char*, o, 0xc);
            unsigned short a = F(unsigned short, tb, off);
            unsigned short b = F(unsigned short, tb + off, 2);
            i++;
            off += 4;
            fn_801BDA74(base + a * 0x24 + 4, base + b * 0x24 + 4, 1);
            m = F(char*, o, 4);
        } while (i < F(unsigned short, m, 0x2e));
    }
    m = F(char*, o, 4);
    i = 0;
    if (i < F(unsigned short, m, 0x30)) {
        do {
            unsigned short a = F(unsigned short, F(char*, m, 0x14), i * 2);
            i++;
            fn_801BDB9C(lbl_80383408[0], F(char*, o, 0xc) + a * 0x24 + 4, 2);
            m = F(char*, o, 4);
        } while (i < F(unsigned short, m, 0x30));
    }
}
