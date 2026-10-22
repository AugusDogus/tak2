extern "C" {
extern float lbl_80405934;                 // virtual screen width (0 = real)
extern int lbl_803A9380[];               // screen width, height
}
// Screen width for widget coordinates.
extern "C" float fn_802D2388(void)
{
    float v = lbl_80405934;
    if (v == 0.0f) return (float)lbl_803A9380[0];
    return v;
}
