extern "C" {
extern int lbl_803A961C[8];              // compare function per state value
int fn_802B1C34(int);                    // render state entry value
void GXSetZMode(int, int, int);         // GXSetZMode(compare, func, update)
}
// Z mode from render states 5 (test), 4 (function) and 6 (write).
extern "C" void RenderState__ApplyZMode(void)
{
    int test = fn_802B1C34(5) == 1;
    int write = fn_802B1C34(6) == 1;
    unsigned f = fn_802B1C34(4);
    int func;
    if (f <= 7) func = lbl_803A961C[f];
    else func = 0;
    GXSetZMode(test, func, write);
}
