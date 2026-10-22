typedef void (*Hook)(void);
extern "C" Hook lbl_803D6C48[];
// Call the per-chunk hook when set.
extern "C" void fn_8029955C(void)
{
    if (lbl_803D6C48[0]) lbl_803D6C48[0]();
}
