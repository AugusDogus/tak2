extern "C" {
extern float lbl_8038187C[];
extern float lbl_80381880[];
int fn_802605D0(void*, float);
}
inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" int fn_8025BBB4(void* o, float v)
{
    return fn_802605D0(o, Clamp(v, lbl_8038187C[0], lbl_80381880[0]));
}
