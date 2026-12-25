#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
extern "C" {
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
    float n = 0.05f;
    float d = 500.0f;
    Color c = { 0x94, 0xb0, 0xb4, 0 };
    fn_802B3F14(n);
    fn_802B3F20(d);
    fn_802B3F84(c);
    fn_802B3F50(1);
    fn_802B3F38(d * 0.4f);
    fn_802B3F44(d);
    fn_802B3F6C(0);
    fn_802B3F78(0.8f);
    fn_802B3F5C(c);
    return 1;
}
