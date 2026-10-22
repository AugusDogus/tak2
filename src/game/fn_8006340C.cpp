#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Cnt { char pad[0x1b8]; S32 cnt[3]; S32 tab; };
extern "C" {
extern char lbl_8034CCB4[], lbl_8034C650[], lbl_8034C63C[];
void fn_80064074(char*, int);
int fn_8006339C(char*, int);
void fn_801C09A4(char*, int, float, float);
void fn_80062AE8(char*);
}
// Inventory page: raise the count on the current tab (capped at what the player has; buzz
// at the cap, click otherwise) (owns its literals).
extern "C" void fn_8006340C(char* p)
{
    if (F(int, p, 0x3e80)) return;
    if (F(int, p, 0x3e7c)) {
        fn_80064074(p, 1);
        return;
    }
    if (!F(int, p, 0x1b4)) return;
    Cnt* c = (Cnt*)p;
    c->cnt[c->tab]++;
    int t = c->tab;
    if (c->cnt[t] > fn_8006339C(p, t)) {
        c->cnt[c->tab] = fn_8006339C(p, c->tab);
        fn_801C09A4(lbl_8034CCB4, 0, 1.0f, 0.0f);
    } else {
        fn_801C09A4(lbl_8034C650, 0, 1.0f, 0.0f);
    }
    fn_80062AE8(p);
}
