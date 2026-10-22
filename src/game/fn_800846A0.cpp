#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
extern "C" {
int fn_801B2210(char*, S32*, int);
void fn_800862D4(char*, int);
GP(S32)* fn_80086358(char*, int);
void fn_802503A4(char*, Pair*);
int fn_80084664(char*);
}
struct Globals { char pad0[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" Globals* lbl_80404F64;
// Save/restore the base record: flags and the item kind (restoring re-fetches the item from the player's inventory).
extern "C" int fn_800846A0(char* o, S32* buf, int save)
{
    buf = (S32*)((char*)buf + fn_801B2210(o, buf, save));
    if (save) {
        buf[0] = F(int, o, 0x348);
        buf[1] = **F(GP(S32)*, o, 0x34c);
    } else {
        F(int, o, 0x348) = buf[0];
        if (buf[1] != -1) {
            char* inv = lbl_80404F64->Get(0) + 0x5c4c;
            fn_800862D4(inv, buf[1]);
            F(GP(S32)*, o, 0x34c) = fn_80086358(inv, buf[1]);
        }
        S32* k = *F(GP(S32)*, o, 0x34c);
        Pair p;
        if (k) p.a = k[1];
        else p.a = (int)k;
        p.b = 0;
        fn_802503A4(o, &p);
    }
    return fn_80084664(o);
}
