#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Cnt { char pad[0x1b8]; S32 cnt[3]; S32 tab; };
extern "C" {
void fn_80064074(char*, int);
void fn_80063D84(char*);
void fn_80063E74(char*);
void fn_802D3E30(void*);
int fn_8006339C(char*, int);
void fn_80062AE8(char*);
}
// Inventory page, select pressed: in the list hand over to fn_80063D84; when counting, mix
// (fn_80063E74); otherwise enter counting mode with the counts capped to what the player has.
extern "C" void fn_80063924(char* p)
{
    if (F(int, p, 0x3e80)) return;
    if (F(int, p, 0x3e7c)) {
        fn_80064074(p, 1);
        return;
    }
    if (!F(int, p, 0x1a4)) {
        if (F(int, p, 0x1b4)) {
            fn_80063E74(p);
        } else {
            F(int, p, 0x1b4) = 1;
            fn_802D3E30(p + 0x314c);
            fn_802D3E30(p + 0x32e8);
            fn_802D3E30(p + 0x1ad0);
            fn_802D3E30(p + 0x1cbc);
            Cnt* c = (Cnt*)p;
            for (int t = 0; t <= 2; t++)
                if (c->cnt[t] > fn_8006339C(p, t)) c->cnt[t] = fn_8006339C(p, t);
            fn_80062AE8(p);
        }
    } else {
        fn_80063D84(p);
    }
}
