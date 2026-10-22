#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8038B3F8[];
extern char lbl_80384500[];
void fn_802FC7C8(void*);
void fn_802FA97C(void*);
void fn_801BAC74(void*);
void fn_801BBA44(void*);
void fn_801BB9E0(void*);
void fn_802BF038(int, int);
void fn_80306BF8(void*, int);
void fn_802C0BD8(void*, int);
void fn_802BD880(void*, int);
void fn_80306C44(void*, int);
}
struct W { char d[0x18]; virtual void S0(int); };
extern "C" void fn_802FA7AC(char* o, int flag)
{
    F(char*, o, 0) = lbl_8038B3F8;
    fn_802FC7C8(o);
    fn_802FA97C(o);
    if (F(void*, o, 0x144))
        fn_801BAC74(F(void*, o, 0x144));
    if (F(void*, o, 0x15c))
        fn_801BAC74(F(void*, o, 0x15c));
    if (F(void*, o, 0x1d8))
        fn_801BBA44(F(void*, o, 0x1d8));
    if (F(unsigned short, o, 0x43c))
        fn_802BF038(F(unsigned short, o, 0x43c), 0);
    if (F(void*, o, 0x458))
        fn_801BB9E0(F(void*, o, 0x458));
    fn_80306BF8(o + 0x440, 2);
    char* p = o + 0x3d4;
    fn_802C0BD8(o + 0x438, 2);
    char* e1 = o + 0x294;
    fn_802BD880(o + 0x41c, 2);
    char* e2 = o + 0x204;
    fn_80306C44(o + 0x404, 2);
    char* e3 = o + 0x1f0;
    fn_80306BF8(p, 2);
    char* e0 = o + 0x3ac;
    if (e0 && e0 != p) {
        do {
            p -= 4;
            fn_802C0BD8(p, 0);
        } while (e0 != p);
    }
    if (e1) {
        p = e0;
        if (e1 != p) {
            do {
                p -= 0x1c;
                ((W*)p)->S0(0);
            } while (e1 != p);
        }
    }
    if (e2) {
        p = o + 0x290;
        if (e2 != p) {
            do {
                p -= 0x1c;
                ((W*)p)->S0(0);
            } while (e2 != p);
        }
    }
    if (e3) {
        p = e2;
        if (e3 != p) {
            do {
                p -= 4;
                fn_802C0BD8(p, 0);
            } while (e3 != p);
        }
    }
    F(char*, o, 0) = lbl_80384500;
    if (flag & 1)
        delete o;
}
