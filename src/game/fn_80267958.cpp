#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80381E50[]; extern float lbl_80381E54[]; void Voice3D__ApplySpatialization(void*); }
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
extern "C" void Voice3D__SetMinDistanceOffset(char* p, float v) {
    F(float, p, 0x90) = Clamp(v, lbl_80381E50[0], lbl_80381E54[0]);
    Voice3D__ApplySpatialization(p);
}
