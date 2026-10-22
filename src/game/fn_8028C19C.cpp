#include "port/types.h"
extern "C" void memset(void*, int, int);
struct IList { GP(char) head; GP(char) tail; S32 count; S32 links; };   // 0x10
struct List { GP(char) head; GP(char) tail; S32 count; };
struct Ring { GP(void) data; S32 count, cap, grow, clear, owns; };
struct Mgr {
    S32 nA;                              // +0x000 records (0xc8 bytes)
    S32 nB;                              // +0x004 voices (0x110 bytes)
    S32 nC;                              // +0x008 events (0x70 bytes)
    GP(char) recA;                          // +0x00c
    IList freeA;                         // +0x010
    IList groups[20];                    // +0x020
    IList groups2[20];                   // +0x160
    char pad2a0[0x430 - 0x2a0];
    GP(char) recB;                          // +0x430
    List freeB;                          // +0x434
    List usedB;                          // +0x440
    GP(char) recC;                          // +0x44c
    List freeC;                          // +0x450
    List usedC;                          // +0x45c
    GP(GP(char)) order;                        // +0x468
    char pad46c[0x480 - 0x46c];
    S32 slots[20];                       // +0x480
    S32 slots2[20];                      // +0x4d0
    char pad520[0x524 - 0x520];
    S32 w524;
    S16 h528;
    S32 w52c, w530, w534;
    char pad538[0x540 - 0x538];
    GP(Ring) rings[5];                      // +0x540
    S32 w554, w558, w55c, w560, w564;
    char rest[0x60c - 0x568];
};
extern "C" {
extern Mgr lbl_803D62B4;
extern S32 lbl_803D6F44[5];
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801B7878(IList*, int, int);      // intrusive list ctor (next, prev offsets)
void fn_801B7890(IList*, char*, int, int);   // chain array elements into intrusive list
void fn_801BBAB8(List*, int);            // list ctor
void fn_801BBACC(List*, char*, int, int);   // chain array elements into list
}
// Init the sound/voice manager: nA records, nB voices, nC events, 40 group lists, five rings.
extern "C" int fn_8028C19C(int nA, int nB, int nC)
{
    Mgr* m = &lbl_803D62B4;
    memset(m, 0, 0x60c);
    int i;
    for (i = 4; i >= 0; i--) lbl_803D6F44[i] = 0;
    for (i = 0; i < 20; i++) {
        m->slots[i] = 0;
        m->slots2[i] = 0;
    }
    m->h528 = -0x7000;
    m->w524 = 0;
    for (i = 0; i < 5; i++) {
        Ring* r = (Ring*)operator new(0x18);
        m->rings[i] = r;
        r->data = 0; r->count = 0; r->cap = 0; r->grow = 8; r->clear = 0; r->owns = 0;
    }
    m->w564 = 0;
    m->w554 = 0; m->w558 = 0; m->w55c = 0; m->w560 = 0;
    if (!nA) return 1;
    m->nA = nA;
    m->recA = fn_801BA0CC(nA * 0xc8, 8);
    fn_801B7878(&m->freeA, 0xc4, 0xc0);
    fn_801B7890(&m->freeA, m->recA, m->nA, 0xc8);
    for (i = 0; i < 20; i++) {
        fn_801B7878(&m->groups[i], 0xc4, 0xc0);
        fn_801B7878(&m->groups2[i], 0xc4, 0xc0);
    }
    m->nB = nB;
    m->recB = fn_801BA0CC(nB * 0x110, 8);
    fn_801BBAB8(&m->freeB, 0xb4);
    fn_801BBACC(&m->freeB, m->recB, m->nB, 0x110);
    fn_801BBAB8(&m->usedB, 0xb4);
    m->nC = nC;
    m->recC = fn_801BA0CC(nC * 0x70, 8);
    fn_801BBAB8(&m->freeC, 0);
    fn_801BBACC(&m->freeC, m->recC, m->nC, 0x70);
    fn_801BBAB8(&m->usedC, 0);
    m->order = (GP(char)*)fn_801BA0CC(m->nA << 2, 8);
    for (i = 0; i < m->nA; i++) {
        S32* r = (S32*)(m->recA + i * 0xc8);
        r[1] = 0;
        r[0] = 0;
    }
    for (i = 0; i < m->nB; i++) {
        S32* r = (S32*)(m->recB + i * 0x110);
        r[1] = 0;
        r[0] = 0;
    }
    m->w534 = 0;
    m->w52c = 1;
    m->w530 = 0;
    return 1;
}
