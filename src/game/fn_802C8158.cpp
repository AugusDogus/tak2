#include "port/types.h"
extern "C" {
extern char lbl_80388288[];
extern F32 lbl_80385004[];
int CMenuItem_ctor(void*);
int CTextItem_ctor(void*);
void CMenuItem_AddChild(void*, void*);
}
extern "C" char* fn_802C8158(char* o) {
    char* a = o + 0x1ac;
    CMenuItem_ctor(o);
    char* b = o + 0x348;
    *(GP(char)*)(o + 0x198) = lbl_80388288;
    CMenuItem_ctor(a);
    CTextItem_ctor(b);
    CMenuItem_AddChild(o, a);
    CMenuItem_AddChild(o, b);
    float f = lbl_80385004[0];
*(S32*)(o + 0x1a4) = 0; *(S32*)(o + 0x1a8) = 0; *(F32*)(o + 0x534) = f; *(F32*)(o + 0x538) = f; *(S32*)(o + 0x53c) = 0; return o; }
