#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80385054[];
extern F32 lbl_80385060[], lbl_80385064[], lbl_80385068[], lbl_8038506C[];
void fn_802CA594(void* p, void* q);
void fn_802CA66C(void* p);
void fn_802D3004(void* p, float a, float b);
void fn_802D309C(void* p, float a, float b);
int fn_802D2230(void* o, void* p);
}
extern "C" int fn_802C9408(char* o)
{
    char* a = o + 0x43c4;
    char* b = o + 0x41d8;
    fn_802CA594(a, lbl_80385054);
    fn_802CA66C(a);
    fn_802D3004(b, lbl_80385060[0], lbl_80385064[0]);
    fn_802D309C(b, lbl_80385068[0], lbl_8038506C[0]);
    return fn_802D2230(o, b);
}
