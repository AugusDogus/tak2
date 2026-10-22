// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RET=fn_801BB8D8=0x92500000,fn_801BB95C=0x92600000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036AE88[];              // vtable of the animation-event handlers
extern Pmf lbl_80360494, lbl_803604A8, lbl_803604BC, lbl_803604D0, lbl_803604E8;   // handler methods
extern char lbl_8036049C[], lbl_803604B0[], lbl_803604C4[], lbl_803604D8[], lbl_803604F0[];   // event names
char* fn_80086240(char* v, char* owner);         // inventory constructor
void fn_80115048(void*, void*, const char*, int);           // in a2=4   register a named member handler on the player
void* fn_801BB8D8(int);                  // new
void* fn_801BB95C(int);                  // new[]
}
static inline void Handler0(char* o, int off)
{
    F(GP(char), o, off) = lbl_8036AE88;
    F(S32, o, off + 4) = 0;
    F(S32, o, off + 8) = 0;
    F(S32, o, off + 0xc) = 0;
}
static inline void Bind(char* o, int off, const Pmf* m, const char* name)
{
    F(GP(char), o, off + 4) = o;
    F(U32, o, off + 8) = m->w[0];
    F(U32, o, off + 0xc) = m->w[1];
    fn_80115048(F(GP(void), o, 0x3e0), o + off, name, 0);
}
// Constructor of a player's item/weapon holder (o) for `owner`: five animation-event handlers (o+0..o+0x40), an
// inventory (+0x50), an empty pointer array of capacity 8 (+0x3d8), flags +0x3a4/+0x3bc = 1, a zero vector +0x3a8
// and scale 1 (+0x3b4); the handlers are then registered on the owner by name. Returns o.
extern "C" char* fn_8011D7C0(char* o, char* owner)
{
    Handler0(o, 0);
    Handler0(o, 0x10);
    Handler0(o, 0x20);
    Handler0(o, 0x30);
    Handler0(o, 0x40);
    fn_80086240(o + 0x50, 0);
    char* arr = (char*)fn_801BB8D8(0x18);
    F(GP(char), arr, 0) = (char*)fn_801BB95C(0x20);
    F(GP(char), o, 0x3d8) = arr;
    F(S32, arr, 0xc) = 8;
    F(S32, arr, 4) = 0;
    F(S32, arr, 8) = 8;
    F(S32, arr, 0x10) = 0;
    F(S32, arr, 0x14) = 0;
    F(S32, o, 0x3dc) = 0;
    F(S32, o, 0x3bc) = 1;
    F(S32, o, 0x3a4) = 1;
    F(GP(char), o, 0x3e0) = owner;
    F(F32, o, 0x3a8) = 0.0f;
    F(F32, o, 0x3b0) = 0.0f;
    F(F32, o, 0x3ac) = 0.0f;
    F(F32, o, 0x3b4) = 1.0f;
    Bind(o, 0, &lbl_80360494, lbl_8036049C);
    Bind(o, 0x10, &lbl_803604A8, lbl_803604B0);
    Bind(o, 0x20, &lbl_803604BC, lbl_803604C4);
    Bind(o, 0x30, &lbl_803604D0, lbl_803604D8);
    Bind(o, 0x40, &lbl_803604E8, lbl_803604F0);
    return o;
}
