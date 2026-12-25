extern "C" float gScreenWidthOverride, gScreenHeightOverride;   // virtual screen size (0 = real)
extern "C" void fn_802D237C(float w, float h)
{
    gScreenWidthOverride = w;
    gScreenHeightOverride = h;
}
