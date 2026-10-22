#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_8026C034(void);
void* fn_8026C3A4(void* a, char* b, int c);
int fn_802E6394(int a, void* b, void* c);
}
extern "C" int fn_802DF6A0(int u, int a, char* p)
{
    void* h = fn_8026C034();
    if (h) {
        void* x = fn_8026C3A4(h, p + 0x18, -1);
        void* y = fn_8026C3A4(h, p + 0x38, -1);
        if (x && y) return fn_802E6394(a, x, y);
    }
    return 0;
}
