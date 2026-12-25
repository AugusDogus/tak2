#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803D5278[];
extern int lbl_803D6A94[];
extern int lbl_80405F88;
void fn_8020973C(char*);
float sinf(float);
void fn_801E2320(char*, float);
float RandRange(int*, float, float);
int Rand__RangeInt(int*, int, int);
void fn_802066D8(char*, float);
int fn_800B653C(int);
}
// Pickup update: base update; bob (two sines) and occasional spin bursts for floating pickups in the
// current area; locked pickups track how many keys remain (owns its literals).
extern "C" void fn_8008711C(char* o)
{
    fn_8020973C(o);
    if (F(unsigned, F(char*, o, 0x4f4), 4) & 4) {
        float dt = lbl_803D5278[0];
        float ph = F(float, o, 0x528) + dt;
        F(float, o, 0x528) = ph;
        F(float, o, 0x52c) = F(float, o, 0x52c) - dt;
        if (F(int, F(char*, F(char*, o, 0x80), 0x94), 0xc) == lbl_803D6A94[0]) {
            float a = sinf(ph + ph);
            float k = 3.0f;
            float b = sinf(F(float, o, 0x528) * k);
            fn_801E2320(o, (a + b) * 0.15f + F(float, o, 0x520));
            if (!(F(float, o, 0x52c) > 0.0f)) {
                F(float, o, 0x52c) = RandRange(&lbl_80405F88, 1.0f, k);
                if (Rand__RangeInt(&lbl_80405F88, 0, 10) <= 4) F(float, o, 0x530) = k;
                else F(float, o, 0x530) = -3.0f;
            }
            fn_802066D8(o, F(float, o, 0x530));
        }
    }
    if (F(int, o, 0x4ec) == 4 && F(int, o, 0x4f8)) {
        int n = fn_800B653C(F(int, o, 0x4f8));
        F(int, o, 0x53c) = n;
        F(float, F(char*, o, 0x80), 0x8c) = 1.0f / ((float)n + 1.0f);
    }
}
