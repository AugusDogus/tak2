#include "port/types.h"
extern "C" {
extern F32 lbl_803845AC[];             // 1.0
extern F32 lbl_803845B0[];             // 0.0
extern char lbl_803D6BE0[];              // fog/config record
void fn_802B1920(int, int);              // set render state entry
int fn_802B1F64(float);                  // float as state value
void fn_802B2458(void);                  // reset channels
void fn_802B8DF0(int);
void fn_802B8E64(int);
}
// Default render state.
extern "C" void fn_802B1D78(void)
{
    fn_802B1920(0x16, -1);
    fn_802B1920(2, 1);
    fn_802B1920(3, 1);
    fn_802B1920(9, 1);
    fn_802B1920(0xf, 0);
    fn_802B1920(0x10, 1);
    fn_802B1920(0x19, fn_802B1F64(lbl_803845AC[0]));
    fn_802B1920(0x1a, fn_802B1F64(lbl_803845AC[0]));
    fn_802B1920(0x1e, fn_802B1F64(lbl_803845AC[0]));
    fn_802B1920(0x17, 0);
    fn_802B1920(6, 1);
    fn_802B1920(7, fn_802B1F64(lbl_803845B0[0]));
    fn_802B1920(8, fn_802B1F64(lbl_803845AC[0]));
    fn_802B1920(0, 2);
    fn_802B1920(1, 1);
    fn_802B1920(4, 5);
    fn_802B1920(5, 1);
    fn_802B1920(0x1b, 0);
    fn_802B1920(0x1c, 0);
    char* c = lbl_803D6BE0;
    if (*(S32*)(c + 0x3c)) {
        fn_802B1920(0x12, 6);
        fn_802B1920(0x13, *(unsigned char*)(c + 0x40));
        fn_802B1920(0x11, 1);
    } else {
        fn_802B1920(0x12, 6);
        fn_802B1920(0x13, 0);
        fn_802B1920(0x11, 1);
    }
    fn_802B1920(0x14, fn_802B1F64(lbl_803845AC[0]));
    fn_802B2458();
    fn_802B8DF0(0);
    fn_802B8DF0(2);
    fn_802B8DF0(1);
    fn_802B8E64(1);
    fn_802B8DF0(3);
    fn_802B8E64(0);
    fn_802B8DF0(3);
}
