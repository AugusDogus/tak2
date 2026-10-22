extern "C" { extern const float lbl_80381F74[]; extern const float lbl_80381F78[]; extern const float lbl_80381F7C[]; extern const float lbl_80381F80[]; extern const float lbl_80381F84[]; float fn_8018C860(float a, float b); float fn_8030BD0C(float a); }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" float fn_8026B338(float x) {
    float c = Clamp(x, lbl_80381F74[0], lbl_80381F78[0]);
    float lo = lbl_80381F74[0];
    if (c > lo) {
        float t = fn_8030BD0C(fn_8018C860(c, lbl_80381F7C[0])) * lbl_80381F80[0];
        float r;
        if (!(t >= lbl_80381F84[0])) r = lbl_80381F84[0];
        else { r = t; if (!(t <= lo)) r = lo; }
        return r;
    }
    return lbl_80381F84[0];
}
