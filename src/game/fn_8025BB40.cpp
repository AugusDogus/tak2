extern "C" {
extern float lbl_80381874[];
extern float lbl_80381878[];
void fn_80262460(float);
}
inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" int fn_8025BB40(void* o, float v)
{
    fn_80262460(Clamp(v, lbl_80381874[0], lbl_80381878[0]));
    return 1;
}
