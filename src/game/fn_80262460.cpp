extern "C" { extern float gMasterVolume; extern float lbl_80381BE8[]; extern float lbl_80381BEC[]; }
inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" void fn_80262460(float v)
{
    gMasterVolume = Clamp(v, lbl_80381BE8[0], lbl_80381BEC[0]);
}
