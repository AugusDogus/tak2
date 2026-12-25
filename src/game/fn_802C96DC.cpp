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
    char pad[0xE0];
    S16 adjust;
    S16 unused;
    GP(void) fn;
} ItemVT2;
}
extern "C" void *BaseMenu__AddCallbackItem(void *arg0, void *arg1, void *a, void *b, void *c) {
    MenuVT *vt = PORT_F(GP(MenuVT), arg0, 0x10);
    void *item = ((void *(*)(void*, void*))vt->fn)((char*)arg0 + vt->adjust, arg1);
    if (item != 0) {
        ItemVT2 *vt2 = PORT_F(GP(ItemVT2), item, 0x10);
        ((void (*)(void*, void*, void*, void*))vt2->fn)((char*)item + vt2->adjust, a, b, c);
    }
    return item;
}
