// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x21,0x80399ae4=0x80
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92300000,0x92300098=0,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x80
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92300000,0x92300098=0x92400000,0x80405708=0x100,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0 PPC_VRET=0x92500000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92300000,0x92300098=0x92400000,0x80405708=0 PPC_VRET=0x92500000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;               // HUD
extern char lbl_80399440[];              // level table (0x34 bytes per level, flags at +0x20)
extern U32 lbl_80405708;                 // flag bits given to linked targets
void fn_8005559C(char*, int, int, float);       // HUD prompt
void fn_800DE194(char* p, char* v);
void fn_80103000(void*, int);
void fn_8010F194(void*, void*);
char* fn_8010F250(char* p);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
char* fn_8012A244(void*);                // the mount of a ride handle
char* fn_8021467C(void*, int);           // camera mode object by id
void fn_80250BD4(void*, void*);
}
struct Link { VS5(a) virtual char* Owner(); };
static inline void Follow(char* o, Link* w)
{
    F(GP(Link), o, 0x374) = w;
    if (w != 0) {
        F(GP(char), o, 0x28) = w->Owner();
        char* t = F(GP(Link), o, 0x374)->Owner();
        U32 bits = lbl_80405708;
        F(GP(char), o, 0x378) = t;
        if (bits != 0) F(U32, t, 0x10c) = F(U32, t, 0x10c) | bits;
    } else {
        F(GP(char), o, 0x28) = 0;
        F(GP(char), o, 0x378) = 0;
    }
}
// Start riding a mount (s: player component, *s = player, ride handle +0xf0): the component is hooked up (its
// state object is s+0x114 except in level 0x21), move 0x6e00 started, the player attached to the mount, the mount
// told about the player (fn_800DE194, +0x8c0, +0x578), the camera's mode-10 value +0x160 saved (+0x110) and mode 13
// given the player and set to 3; the mount becomes the player's carrier (+0x28, flag 0x10000) and follows the
// player's link (+0x98); outside levels with flag 0x80 the ride prompt 0x3e is shown for 5 s.
extern "C" void fn_8015585C(char* s)
{
    fn_8010F194(F(GP(void), s, 0), s + 8);
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) != 0x21) F(GP(char), s, 0x44) = s + 0x114;
    fn_801187FC(F(GP(char), s, 0), 0x6e00, 1, 0, 0, 1);
    char* pl = F(GP(char), s, 0);
    fn_80250BD4(pl, fn_8012A244(F(GP(void), s, 0xf0)));
    char* m = fn_8012A244(F(GP(void), s, 0xf0));
    fn_800DE194(m, fn_8010F250(F(GP(char), s, 0)));
    m = fn_8012A244(F(GP(void), s, 0xf0));
    F(GP(char), m, 0x8c0) = F(GP(char), s, 0);
    m = fn_8012A244(F(GP(void), s, 0xf0));
    F(GP(char), m, 0x578) = F(GP(char), s, 0);
    char* cams = F(GP(char), F(GP(char), s, 0), 0x5bc4) + 0x70;
    char* c = fn_8021467C(cams, 0xa);
    F(F32, s, 0x110) = F(F32, c, 0x160);
    c = fn_8021467C(cams, 0xd);
    F(GP(char), c, 0x10) = F(GP(char), s, 0);
    fn_80103000(c, 3);
    m = fn_8012A244(F(GP(void), s, 0xf0));
    F(GP(char), F(GP(char), s, 0), 0x28) = m;
    if (m != 0) F(U32, m, 0x10c) = F(U32, m, 0x10c) | 0x10000;
    m = fn_8012A244(F(GP(void), s, 0xf0));
    Follow(m, F(GP(Link), F(GP(char), s, 0), 0x98));
    U32 flags = F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    if (!(flags & 0x80)) fn_8005559C(lbl_80404EDC + 0x516c, 0x3e, 1, 5.0f);
}
