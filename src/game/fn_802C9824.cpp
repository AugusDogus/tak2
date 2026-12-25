// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    char pad[0xA0];
    S16 adjust;
    S16 unused;
    GP(void) fn;
} MenuVT;

typedef struct {
    char pad[0xF0];
    S16 adjust;
    S16 unused;
    GP(void) fn;
} ItemVT2;

void *BaseMenu__AddFunctionWithArgItem(void *arg0, void *arg1, void *arg2, void *arg3) {
    MenuVT *vt = *(GP(MenuVT) *)((char *)arg0 + 0x10);
    void *item = ((void *(*)(void *, void *))vt->fn)((char *)arg0 + vt->adjust, arg1);
    if (item != 0) {
        ItemVT2 *vt2 = *(GP(ItemVT2) *)((char *)item + 0x10);
        ((void (*)(void *, void *, void *))vt2->fn)((char *)item + vt2->adjust, arg2, arg3);
    }
    return item;
}
}
