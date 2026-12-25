extern "C" {
extern float gScreenWidthOverride;                 // virtual screen width (0 = real)
extern int gScreenWidth[];               // screen width, height
}
// Screen width for widget coordinates.
extern "C" float GetScreenWidthF(void)
{
    float v = gScreenWidthOverride;
    if (v == 0.0f) return (float)gScreenWidth[0];
    return v;
}
