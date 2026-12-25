#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803885E8[];
void CTextItem_dtor(void*, int);
void CMenuItem_dtor(void*, int);
}
struct Pg { char d[0x198]; virtual ~Pg(); };
struct Page { char d[0x19c]; ~Page() { CMenuItem_dtor(this, 2); } };
struct Last { char d[0x19c]; ~Last() { CTextItem_dtor(this, 2); } };
struct Screen {
    char base[0x19c];
    Page p1, p2;
    Pg a[5];
    Page p3;
    Pg b[5];
    Page p4;
    Pg c[5];
    Page p5;
    Pg d[5];
    Page p6;
    Last p7;
    ~Screen() { F(char*, this, 0x198) = lbl_803885E8; }
};
extern "C" void fn_802D9C94(Screen* s, int flag)
{
    s->~Screen();
    CMenuItem_dtor(s, flag);
}
