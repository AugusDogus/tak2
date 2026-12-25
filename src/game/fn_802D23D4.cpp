extern "C" {
extern float gScreenHeightOverride;                 // virtual screen height (0 = real)
extern int gScreenWidth[];               // screen width, height
}
// Screen height for widget coordinates.
extern "C" float GetScreenHeightF(void)
{
    float v = gScreenHeightOverride;
    if (v == 0.0f) return (float)gScreenWidth[1];
    return v;
}
