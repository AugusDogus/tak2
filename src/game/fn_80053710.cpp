#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
extern "C" {
extern const F32 lbl_8034F1FC[];
extern const F32 lbl_8034F200[];
extern const F32 lbl_8034F204[];
extern const F32 lbl_8034F208[];
void fn_802B3F14(float);
void fn_802B3F20(float);
void fn_802B3F84(Color);
void fn_802B3F50(int);
void fn_802B3F38(float);
void fn_802B3F44(float);
void fn_802B3F6C(int);
void fn_802B3F78(float);
void fn_802B3F5C(Color);
}

// Fog / clear colour defaults.
extern "C" int fn_80053710(void) {
    Color c = { 0x94, 0xb0, 0xb4, 0 };
    float d = lbl_8034F200[0];
    fn_802B3F14(lbl_8034F1FC[0]);
    fn_802B3F20(d);
    fn_802B3F84(c);
    fn_802B3F50(1);
    fn_802B3F38(d * lbl_8034F204[0]);
    fn_802B3F44(d);
    fn_802B3F6C(0);
    fn_802B3F78(lbl_8034F208[0]);
    fn_802B3F5C(c);
    return 1;
}
