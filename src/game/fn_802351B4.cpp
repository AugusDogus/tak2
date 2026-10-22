#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Src { char pad[0x30]; virtual int Get(void* buf); };
extern "C" {
extern char lbl_8037FC60[];
void fn_802305E0(void*, void*, void*, void*);
void fn_80230664(void*, void*, void*);
void fn_802378E0(void*, void*);
}
// out a2=0
extern "C" char* fn_802351B4(char* o, Src* e)
{
    int buf[0x14];
    if (!e)
        return 0;
    if (!e->Get(buf))
        return 0;
    char* a = o + 0x4c;
    char* list = F(char*, o, 0x3c);
    char* cur = list;
    char* ar = F(char*, a, 4);
    char* p;
    if (ar) {
        int pos = F(int, ar, 0xc);
        if ((unsigned)(pos + 0x24) < F(unsigned, ar, 0x14)) {
            p = F(char*, ar, 0) + pos;
            F(int, p, 4) = F(int, ar, 0x10);
            F(int, ar, 0x10) = F(int, ar, 0xc);
            F(int, ar, 0xc) = pos + 0x24;
            F(int, p, 8) = pos + 0x24;
            F(int, p, 0xc) = F(int, ar, 0xc);
        } else
            p = 0;
        if (p) {
            F(int, p, 0x18) = 0;
            F(char*, p, 0x10) = lbl_8037FC60;
            F(char*, p, 0) = ar;
            F(int, p, 0x1c) = 0;
            F(char*, p, 0x20) = F(char*, ar, 0) + F(int, ar, 0xc);
        }
    } else {
        p = (char*)operator new(0x24);
        F(int, p, 0x14) = 5;
        F(char*, p, 0x10) = lbl_8037FC60;
        F(int, p, 0x20) = 0;
        F(int, p, 0) = 0;
        F(int, p, 0x1c) = 0;
        F(int, p, 0x18) = 0;
    }
    F(char*, a, 8) = p;
    if (!p)
        return 0;
    F(int, p, 0x18) = 0;
    if (buf[0] == 1) {
        for (; cur; cur = F(char*, cur, 0x10c))
            fn_802305E0(cur, F(char*, a, 8), buf + 5, buf + 8);
    } else {
        if (buf[0] == 2)
            fn_802378E0(buf + 1, buf + 11);
        for (; cur; cur = F(char*, cur, 0x10c))
            fn_80230664(cur, F(char*, a, 8), buf + 1);
    }
    F(int, a, 0xc) = -1;
    return o + 0x34;
}
