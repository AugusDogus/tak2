#include "game/sysglob.h"
extern "C" int fn_801B9E80(int, int, int, int, int);
extern "C" int fn_801B89A0(int a, int b, int c, int d) {
    return fn_801B9E80(lbl_803A6924.heap, a, b, c, d);
}
