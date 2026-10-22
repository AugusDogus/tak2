#include "port/types.h"
struct Rec { U16 id, id2; GP(char) base; S32 used; S32 xc; S32 flags; };   // flags bit 31: active
extern "C" {
void fn_8028D62C(unsigned short, int);
void fn_80287DAC(unsigned short);
char* fn_802735E8(Rec*, unsigned short, char*, int, U16*, GP(char)*, S32*, S32*);   // first entry
char* fn_80273668(void);                 // next entry
void fn_80274D00(char*, unsigned short); // unload entry
void fn_801BAC74(void*);                 // free
void fn_802730E8(Rec*);                  // remove record's group
}
// Unload a file record (an active one only when forced); 0 when refused.
extern "C" int fn_80274C38(Rec* r, int force)
{
    if (!r) return 1;
    if (r->flags < 0 && !force) return 0;
    fn_8028D62C(r->id2, 0);
    fn_80287DAC(r->id);
    unsigned short kind;
    for (char* e = fn_802735E8(r, 0xfffe, 0, 0, &kind, 0, 0, 0); e; e = fn_80273668())
        fn_80274D00(e, kind);
    if (r->base) {
        fn_801BAC74(r->base);
        r->base = 0;
    }
    fn_802730E8(r);
    fn_801BAC74(r);
    return 1;
}
