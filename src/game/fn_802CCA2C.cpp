#include "port/types.h"
#include "game/vtab.h"
struct Label { char d[0x19c]; };
struct Text { char d[0x1ec]; };
struct Panel { char d[0x2b74]; Text text; char tail[0x10]; };
struct Item;
struct ItemBase { char pad[0x10]; VS8(a) virtual void s8(); virtual Item* Next(); };
struct Item : ItemBase { char p14[4]; Text text; };
struct ListBase { char pad[0x10]; VS8(a) VS3(b) virtual Item* First(); VS2(c) virtual int Count(); };
struct List : ListBase {
    Label root;
    Panel back;
    Panel front;
};
extern "C" {
float fn_802D405C(void*);
float fn_802D4064(void*);
void fn_802D3130(void*, float, float);
void fn_802D9E60(void*);
void fn_802DBEA0(void*);
void fn_802DBF10(void*);
float fn_802DBF80(void*);
float fn_802D8A90(void*);
void fn_802D8A88(void*, float);
void CMenuItem_SetSize(void*, float, float);
void CMenuItem_SetPos(void*, float, float);
void CMenuItem_Draw(void*);
}
static inline void AtLeast(float& a, float b) { if (!(a >= b)) a = b; }
extern "C" void fn_802CCA2C(List* o)
{
    float w = fn_802D405C(&o->front);
    fn_802D3130(&o->back, w, fn_802D4064(&o->front));
    fn_802D9E60(&o->back);
    fn_802DBEA0(&o->front);
    fn_802DBF10(&o->front);
    float border = fn_802DBF80(&o->front);
    fn_802D405C(&o->front);
    float h = fn_802D4064(&o->front) - border * 0.66f - border;
    int n = o->Count();
    float step = h / (float)n;
    float size = step;
    size *= 1.2f;
    float top = step * 0.5f + border;
    if (!(size >= 35.0f)) size = 35.0f;
    if (!(size <= fn_802D8A90(&o->front.text) * 0.75f)) size = fn_802D8A90(&o->front.text) * 0.75f;
    Item* it = o->First();
    for (int i = 0; i < n; i++) {
        Text* t = &it->text;
        fn_802D8A88(t, size);
        CMenuItem_SetSize(t, 0.5f, 0.5f);
        CMenuItem_SetPos(t, fn_802D405C(&o->front) * 0.5f, step * (float)i + top);
        it = it->Next();
    }
    CMenuItem_Draw(&o->root);
}
