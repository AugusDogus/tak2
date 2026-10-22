extern "C" {
extern int lbl_803A961C[8];              // compare function per state value
int fn_802B1C34(int);                    // render state entry value
void fn_80323600(int);                   // GXSetZCompLoc
void fn_80322F44(int, unsigned char, int, int, unsigned char);   // GXSetAlphaCompare
}
// Alpha test from render states 0x11 (enable), 0x12 (function) and 0x13 (reference 0..255).
extern "C" void fn_802BBD1C(void)
{
    if (fn_802B1C34(0x11) == 1) {
        unsigned f = fn_802B1C34(0x12);
        int func;
        if (f <= 7) func = lbl_803A961C[f];
        else func = 7;
        int ref = fn_802B1C34(0x13);
        if (ref < 0) ref = 0;
        else if (ref > 0xff) ref = 0xff;
        unsigned char r = ref;
        fn_80323600(0);
        fn_80322F44(func, r, 0, 7, 0);
    } else {
        fn_80323600(1);
        fn_80322F44(7, 0, 0, 7, 0);
    }
}
