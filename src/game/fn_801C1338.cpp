#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=0,a2=0xffff
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D4A40[];              // intrusive list {head, tail, owns, count} (next +0x3c, prev +0x40)
extern char lbl_803D4A50[];              // shader parameter object
extern char lbl_803D525C[];              // game clock
char* fn_801C0FE0(char*);                // ctor
void fn_801C1024(char*, int);            // dtor
void fn_801C146C(char*);                 // clock reset
void fn_801BB9E0(void*);                 // operator delete
}
// Static construction / destruction of this file's globals (priority 0xffff): the list, the
// shader parameter object and the game clock (blend 0.95, max step 100 ms).
extern "C" void fn_801C1338(int init, int prio)
{
    if (prio != 0xffff) return;
    char* L = lbl_803D4A40;
    if (init) {
        F(int, L, 0xc) = 0;
        F(int, L, 0) = 0;
        F(int, L, 8) = 1;
        F(int, L, 4) = 0;
        fn_801C0FE0(lbl_803D4A50);
        float k = 0.95f;
        F(int, lbl_803D525C, 0x48) = 100;
        F(float, lbl_803D525C, 0x38) = 1.0f - k;
        F(float, lbl_803D525C, 0x34) = k;
        fn_801C146C(lbl_803D525C);
        return;
    }
    fn_801C1024(lbl_803D4A50, 2);
    if (F(int, L, 8) && F(char*, L, 0)) {
        do {
            char* n = F(char*, L, 0);
            F(char*, L, 0) = F(char*, n, 0x3c);
            if (F(char*, L, 4) == n) F(char*, L, 4) = F(char*, n, 0x40);
            else F(char*, F(char*, n, 0x3c), 0x40) = F(char*, n, 0x40);
            if (F(int, L, 8)) {
                fn_801BB9E0(n);
            } else {
                F(int, n, 0x3c) = 0;
                F(int, n, 0x40) = 0;
            }
            F(int, L, 0xc)--;
        } while (F(char*, L, 0));
    }
}
