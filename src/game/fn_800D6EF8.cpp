// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_RET=fn_80099780=0x92400000 PPC_VRET=0x92500000
// ppcdiff-run: --sane PPC_RET=fn_80099780=0x92400000 PPC_VRET=0x92500000 PPC_POKE=a1+0x908=0,a1+0x894=1,0x80405708=0
// ppcdiff-run: --sane PPC_RET=fn_80099780=0x92400000 PPC_VRET=0x92500000 PPC_POKE=a1+0x908=0x92600000,a1+0x894=2,0x80405708=0x100
// ppcdiff-run: --sane PPC_RET=fn_80099780=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern const float lbl_8035D2F4[], lbl_8035D2F8[];   // 4, 1
extern char lbl_803523A0[];              // object name
extern char lbl_8034BB90[];              // ""
extern U32 lbl_80405708;                 // flag bits given to linked targets
char* fn_80099780(char*, const char*, char*, char*, char*, int, float);   // create an object by name; in a5=3
void fn_800B6808(char*, int);            // set action
void fn_8023B8C8(char*, int, int, int, int);   // play animation
}
struct Helpers { GP(char) a[3]; GP(char)& operator[](int i) { return a[i]; } };
struct HL { S32 n; S32 pad; GP(char) a[3]; GP(char)& operator[](int i) { return a[i]; } void Add(char* v) { a[n] = v; n++; } };
struct Link { VS5(a) virtual char* Owner(); };
// Make `o` follow the link `w` (the +0x190 sub-object of another creature, or 0).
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
// A creature (s) summons a helper: animation 0x700, a 4 s timer (+0x890), and an object created at its position.
// The creature follows the helper; the helper follows the creature and then the creature's own target (+0x908),
// plays 0x400, gets flag 0x20000, health 1 and +0xac8 = 1, and is appended to the creature's helper list
// (+0x89c, count +0x894). The creature then takes action 1 and is busy since now.
extern "C" void fn_800D6EF8(char* s)
{
    fn_8023B8C8(s, 0x700, 1, 0, 0);
    F(F32, s, 0x890) = lbl_803D527C[0] + lbl_8035D2F4[0];
    char* n = fn_80099780(lbl_803523A0, lbl_803523A0, lbl_8034BB90, lbl_8034BB90, s + 0x34, -1, F(F32, s, 0x2a4));
    if (n != 0) {
        Follow(s, (Link*)(n + 0x190));
        Follow(n, (Link*)(s + 0x190));
        char* t = F(GP(char), s, 0x908);
        Follow(n, t != 0 ? (Link*)(t + 0x190) : (Link*)0);
        fn_8023B8C8(n, 0x400, 1, 0, 0);
        F(S32, n, 0xac8) = 1;
        F(U32, n, 0x10c) = F(U32, n, 0x10c) | 0x20000;
        F(F32, n, 0x830) = lbl_8035D2F8[0];
        ((HL*)(s + 0x894))->Add(n);
    }
    fn_800B6808(s, 1);
    F(S32, s, 0x960) = 1;
    F(F32, s, 0x964) = lbl_803D527C[0];
}
