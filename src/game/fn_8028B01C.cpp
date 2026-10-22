#include "port/types.h"
#include "game/vtab.h"
struct Slot { char a[0x38]; U32 id; char d[0x20]; };
extern "C" {
extern char lbl_803D6224[];
void fn_802BAE90(void* p);
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
void fn_8028B2EC(void);
void fn_8028B80C(void);
}
extern "C" int fn_8028B01C(unsigned h)
{
    char* g = lbl_803D6224;
    char* t = PORT_F(char*, g, 4);
    char* s = t + (h >> 16) * 0x5c;
    if (PORT_F(unsigned, s, 0x38) != h) return 0;
    PORT_F(S32, s, 0x38) = 0;
    fn_802BAE90(s + 4);
    fn_801BBB44(g + 0x14, s);
    fn_801BBC00(g + 8, s);
    fn_8028B2EC();
    fn_8028B80C();
    return 1;
}
