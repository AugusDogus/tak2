#include "port/types.h"
struct Item {
    F32 f0, f4, f8, fc, f10, f14, f18, f1c, f20;
    S32 f24, f28;
};
struct Table {
    char p0[0x2c];
    GP(Item) items;
};
// (Re)allocates the item table and sets every entry to its defaults.
extern "C" void fn_80149E30(Table* t, int n)
{
    if (t->items) delete[] (char*)t->items;
    t->items = (Item*)operator new[](n * sizeof(Item));
    for (int i = 0; i < n; i++) {
        t->items[i].f0 = 5.0f;
        t->items[i].f4 = 1.0f;
        t->items[i].f8 = 6.0f;
        t->items[i].fc = 0.05f;
        t->items[i].f10 = 1.0f;
        t->items[i].f14 = 5.0f;
        t->items[i].f18 = 1.0f;
        t->items[i].f1c = 1.0f;
        t->items[i].f20 = 4.4f;
        t->items[i].f24 = 0;
        t->items[i].f28 = 0;
    }
}
