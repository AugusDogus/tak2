#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Color { unsigned char r, g, b, a; };
extern "C" {
extern S32 lbl_80404E7C;
void fn_80299590(int, int, int);
void fn_80299680(int, float, S32*, int, float, float, int, int);
}

// Resume the level music after a cutscene (mode +0x58: 0 restart, 1 fade back in).
extern "C" void fn_8003C25C(char* p) {
    switch (F(int, p, 0x58)) {
    case 0:
        fn_80299590(0, 1, 0);
        break;
    case 1: {
        S32 v = lbl_80404E7C;
        fn_80299680(0, 0.5f, &v, 1, 0.0f, 0.0f, 1, 0);
        break;
    }
    }
}
