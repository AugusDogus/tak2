#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern unsigned char lbl_804070F9[1], lbl_804070FA[1], lbl_804070FB[1], lbl_804070FF[1], lbl_80407101[1], lbl_80407102[1];
extern unsigned lbl_803833B8[2];
void fn_802C0C7C(void*);
void fn_802C0E3C(void*);
int fn_80280BD0(void*, void*, int);
void fn_8027BA84(void*);
void fn_8027A6C0(void*, unsigned, float);
void fn_80279F90(void*);
void fn_8027A224(void*, float);
void fn_8027BEB8(void*, int, void*, void*);
void fn_8027C8FC(void*, int);
}
extern "C" int fn_80279C40(char* o, float dt, int arg)
{
    for (unsigned i = 0; i < F(unsigned short, F(char*, o, 4), 0x32); i++)
        fn_802C0C7C(F(char*, o, 0x14) + i * 4);
    unsigned f = F(unsigned char, o, 0x4c);
    unsigned mask;
    int go = 1;
    if (f & 1) {
        mask = lbl_804070FB[0] | lbl_80407101[0] | lbl_80407102[0];
    } else {
        char* P = F(char**, o, 0xc)[F(unsigned short, F(char*, o, 4), 0x34) * 9];
        char* Q = F(char*, P, 0);
        int idx = F(int, P, 4);
        char* C = F(char*, Q, 0);
        char* pos = F(char*, C, 0x2c) + idx * F(int, C, 0x24);
        int r = fn_80280BD0(F(void*, o, 0x48), pos, arg);
        mask = F(unsigned char, F(char*, o, 0x44) + 0x1c, r);
        if (!(lbl_804070F9[0] & mask))
            go = 0;
        else {
            f = F(unsigned char, o, 0x4c);
            if (f & 2)
                mask = (mask & ~(unsigned)lbl_804070FA[0]) | (lbl_804070FB[0] | lbl_80407101[0]);
        }
    }
    if (go && (lbl_804070F9[0] & mask)) {
        if (f & 2)
            fn_8027BA84(o);
        if (lbl_804070FA[0] & mask)
            fn_8027A6C0(o, mask, dt);
        else if (lbl_804070FB[0] & mask)
            fn_80279F90(o);
        else
            fn_8027A224(o, dt);
        F(unsigned char, o, 0x4c) = 0;
    } else
        F(unsigned char, o, 0x4c) = F(unsigned char, o, 0x4c) | 2;
    if (lbl_80407101[0] & mask) {
        for (unsigned i = 0; i < F(unsigned short, F(char*, o, 4), 0x28); i++) {
            unsigned tmp[2];
            tmp[0] = lbl_803833B8[0];
            tmp[1] = lbl_803833B8[1];
            char* P = F(char**, o, 0xc)[i * 9];
            char* C = F(char*, F(char*, P, 0), 0);
            char* pos = F(char*, C, 0x2c) + (F(int, P, 4) * F(int, C, 0x24) + F(int, C, 0x40));
            fn_8027BEB8(o, i, pos, tmp);
        }
    }
    if (lbl_80407102[0] & mask)
        for (unsigned i = 0; i < F(unsigned short, F(char*, o, 4), 0x28); i++)
            fn_8027C8FC(o, i);
    for (unsigned i = 0; i < F(unsigned short, F(char*, o, 4), 0x32); i++)
        fn_802C0E3C(F(char*, o, 0x14) + i * 4);
    int ret = 0;
    if (lbl_804070FA[0] & mask)
        if (lbl_804070FF[0] & mask)
            ret = 1;
    return ret;
}
