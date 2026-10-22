// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=1 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=4 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=6 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xa PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xb PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xe PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xf PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x11 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x14 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x16 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x29 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x2c PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=2 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=5 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=7 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=9 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xc PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xd PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x10 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x12 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x15 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x17 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x28 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x2a PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x2d PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x29 PPC_RET=fn_80099780=0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member
extern "C" {
extern char lbl_8036C720[];              // vtable of the component
extern char lbl_8036C830[], lbl_8036C818[];     // vtables of its state objects (three plain ones, the last)
extern Pmf lbl_80364DBC, lbl_80364DC4, lbl_80364DCC, lbl_80364DD4;   // state update methods
extern char* lbl_80404F64;               // game globals
extern char lbl_803D53E4[];              // file system (+0 current directory)
extern char lbl_8034BB90[];              // ""
extern char lbl_80364DDC[], lbl_80364DE4[], lbl_80364DF0[], lbl_80364E08[], lbl_8035CD68[];   // prop class, model, name, animation, bone
extern char lbl_803D613C[];
extern U32 lbl_80405BE8, lbl_80405C24;   // collision flag bits
char* fn_80099780(const char*, const char*, const char*, const char*, char*, int, float);   // create a prop object
void fn_8013DBD8(void*, int, int);                 // base constructor
void fn_80190DEC(char*, const char*);    // out a1=4   (strcpy)
void fn_801CB128(void* g, const char* path);    // in a2=4
void fn_80204A04(char*);
int fn_8023B99C(char*, const char*);     // bone index
void fn_802AB940(void*, int, const char*, int);
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
// Constructor of a player move component (s): four state objects (s+0x110..s+0x140) wired into the component's
// state links; in the levels that use it (s+0x18c) its prop object (s+0x154) is created from the root directory, set
// up for collision, its bone index kept (s+0x1a4), and in level 0x29 its animation 3 loaded with the model's
// flag byte temporarily raised.
extern "C" char* fn_80161CF0(char* s, int pa4, int pa5)
{
    fn_8013DBD8(s, pa4, pa5);
    F(GP(char), s, 4) = lbl_8036C720;
    State(s, 0x110, lbl_8036C830, &lbl_80364DBC);
    State(s, 0x120, lbl_8036C830, &lbl_80364DC4);
    State(s, 0x130, lbl_8036C830, &lbl_80364DCC);
    State(s, 0x140, lbl_8036C818, &lbl_80364DD4);
    F(GP(char), s, 0xec) = s + 0x140;
    F(GP(char), s, 0x74) = s + 0x110;
    F(GP(char), s, 0x38) = s + 0x120;
    int used;
    switch (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4)) {
    case 1: case 4: case 6: case 0xa: case 0xb: case 0xe: case 0xf: case 0x11: case 0x14: case 0x16: case 0x29: case 0x2c:
        used = 1;
        break;
    default:
        used = 0;
        break;
    }
    F(S32, s, 0x18c) = used;
    F(S32, s, 0x154) = 0;
    if (F(S32, s, 0x18c) != 0) {
        PORT_TEMP0(char, saved[0x100]);
        fn_80190DEC(saved, F(GP(char), lbl_803D53E4, 0));
        fn_801CB128(lbl_803D53E4, lbl_8034BB90);
        F(GP(char), s, 0x154) = fn_80099780(lbl_80364DDC, lbl_80364DE4, lbl_8034BB90, lbl_80364DF0, lbl_803D613C, -1, 0.0f);
        fn_801CB128(lbl_803D53E4, saved);
        if (F(GP(char), s, 0x154) != 0) {
            fn_80204A04(F(GP(char), s, 0x154));
            F(U32, F(GP(char), s, 0x154), 0x1c) = lbl_80405BE8;
            F(U32, F(GP(char), s, 0x154), 0x10) |= lbl_80405C24;
            F(U8, s, 0x1a4) = (U8)fn_8023B99C(F(GP(char), s, 0x154), lbl_8035CD68);
            if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x29) {
                char* q = F(GP(char), F(GP(char), F(GP(char), s, 0x154), 0x80), 0xfc);
                U8 old = F(U8, q, 4);
                F(U8, q, 4) = old | 2;
                fn_802AB940(F(GP(void), F(GP(char), s, 0x154), 0x80), 3, lbl_80364E08, 1);
                F(U8, F(GP(char), F(GP(char), F(GP(char), s, 0x154), 0x80), 0xfc), 4) = old;
            }
        }
    }
    return s;
}
