#include "port/types.h"
struct Big { char d[0x53c]; };
extern "C" {
extern F32 lbl_8038523C[];
char* fn_802CE21C(void*, int);
void Sphere__EnsureAnimSet(void*, int);
void CTextItem_SetText(void*, int);
void CMenuItem_SetSize(void*, float, float);
void CMenuItem_AddChild(void*, void*);
void CMenuItem_SetColor(void*, float, float, float, float);
void EzNode__AddChild(void*, void*);
}
struct O { char pad[0xaa8c]; F32 a[8]; };
extern "C" void BaseMenu_AddItem(char* o, int a, int b)
{
    char* n = fn_802CE21C(new Big, b);
    if (n) {
        char* p = n + 0x18;
        Sphere__EnsureAnimSet(p, 0);
        CTextItem_SetText(p, a);
        CMenuItem_SetSize(p, lbl_8038523C[0], lbl_8038523C[0]);
        CMenuItem_AddChild(o + 0x1a0, p);
        O* q = (O*)o;
        if (n == *(GP(char)*)(o + 0xaa84)) CMenuItem_SetColor(p, q->a[4], q->a[5], q->a[6], q->a[7]);
        else CMenuItem_SetColor(p, q->a[0], q->a[1], q->a[2], q->a[3]);
    }
    EzNode__AddChild(o + 0xaa70, n);
}
