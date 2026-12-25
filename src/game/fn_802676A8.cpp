#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_80381E40[]; extern float lbl_80381E44[]; void fn_802676F8(void*); }
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
extern "C" void Voice2D__SetPan(char* p, float v) {
    F(float, p, 0x58) = Clamp(v, lbl_80381E40[0], lbl_80381E44[0]);
    fn_802676F8(p);
}
