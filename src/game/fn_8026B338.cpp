extern "C" { float fn_8018C860(float a, float b); float fn_8030BD0C(float a); }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" float fn_8026B338(float x) {
    float c = Clamp(x, 0.0f, 1.0f);
    if (c > 0.0f) return Clamp(fn_8030BD0C(fn_8018C860(c, 1.0f / 3.0f)) * 100.0f, -100.0f, 0.0f);
    return -100.0f;
}
