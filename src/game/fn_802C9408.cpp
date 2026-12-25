#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80385054[];
extern F32 lbl_80385060[], lbl_80385064[], lbl_80385068[], lbl_8038506C[];
int fn_802CA594(void* p, void* q);
void fn_802CA66C(void* p);
void CMenuItem_SetPos(void* p, float a, float b);
void CMenuItem_SetSize(void* p, float a, float b);
int CMenuItem_AddChild(void* o, void* p);
}
extern "C" int fn_802C9408(char* o)
{
    char* a = o + 0x43c4;
    char* b = o + 0x41d8;
    fn_802CA594(a, lbl_80385054);
    fn_802CA66C(a);
    CMenuItem_SetPos(b, lbl_80385060[0], lbl_80385064[0]);
    CMenuItem_SetSize(b, lbl_80385068[0], lbl_8038506C[0]);
    return CMenuItem_AddChild(o, b);
}
