extern "C" {
extern float lbl_80405938;                 // virtual screen height (0 = real)
extern int lbl_803A9380[];               // screen width, height
}
// Screen height for widget coordinates.
extern "C" float fn_802D23D4(void)
{
    float v = lbl_80405938;
    if (v == 0.0f) return (float)lbl_803A9380[1];
    return v;
}
