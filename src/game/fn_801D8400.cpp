#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801F8C04(void* p);
int fn_80190D44(const char* a, const char* b);
void fn_802AB564(void* o, int ch, int v);
void fn_801BB9E0(void* p);   // operator delete
}
// Sets the channel to 1 when the owner's current name equals the name argument (case-insensitive), else 0.
extern "C" void fn_801D8400(char* o, int ch)
{
    int own;
    int r = 0;
    char* name = fn_802AB73C(o, ch, &own);
    char* cur = fn_801F8C04(PORT_F(char*, o, 0xc8));
    if (cur) r = fn_80190D44(cur, name) == 0;
    fn_802AB564(o, ch, r);
    if (own) fn_801BB9E0(name);
}
