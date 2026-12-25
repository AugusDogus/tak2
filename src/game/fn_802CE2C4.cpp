#include "port/types.h"
struct Label { char d[0x19c]; };
struct Title { char d[0x1ec]; };
struct Items { char d[0x40a0]; };
struct Frame { char d[0x81c]; };
struct List { char d[0x14]; };
struct Menu {
    char base[0x198];
    GP(char) vt;
    S32 f19c;
    Label root;
    char p33c[0x5c80 - 0x33c];
    Title title;
    Items items;
    Frame frame;
    Label hint;
    Label status;
    S32 faa60;
    U32 key;
    S32 faa68, faa6c;
    List list;
    S32 node0, node1;
    char paa8c[0xaabc - 0xaa8c];
    U32 faabc;
    S32 faac0[2];
    F32 faac8;
    S32 faacc[11];
    S32 faaf8, faafc;
    S32 fab00[2];
    S32 fab08;
};
extern "C" {
extern char lbl_80386240[];
int fn_802CD674(void*);
int CTextItem_ctor(void*);
int fn_802C898C(void*);
int fn_802C8530(void*);
int CMenuItem_ctor(void*);
int EzNode__ctor(void*);
void fn_802CF558(void*, int);
void fn_802CF6D0(void*, int);
void CMenuItem_AddChild(void*, void*);
void fn_802CDA1C(void*, float, int);
void BaseMenu_Transition(void*, float, int);
}
extern "C" Menu* fn_802CE2C4(Menu* o)
{
    fn_802CD674(o);
    o->vt = lbl_80386240;
    CTextItem_ctor(&o->title);
    fn_802C898C(&o->items);
    fn_802C8530(&o->frame);
    CMenuItem_ctor(&o->hint);
    CMenuItem_ctor(&o->status);
    EzNode__ctor(&o->list);
    o->fab08 = 0;
    o->node0 = 0;
    o->node1 = 0;
    o->faaf8 = 0;
    o->faafc = 0;
    o->key = 0x80000000;
    o->f19c = 0;
    o->faac8 = 0.0f;
    o->faa68 = 0;
    o->faa6c = 0;
    o->faabc = 0x80000002;
    fn_802CF558(o, 1);
    fn_802CF6D0(o, 0);
    CMenuItem_AddChild(&o->root, &o->title);
    CMenuItem_AddChild(&o->root, &o->status);
    CMenuItem_AddChild(&o->root, &o->frame);
    CMenuItem_AddChild(&o->root, &o->items);
    fn_802CDA1C(o, 0.0f, 0);
    BaseMenu_Transition(o, 0.0f, 0);
    return o;
}
