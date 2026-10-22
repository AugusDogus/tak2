// ppcdiff-run: PPC_ARGS=a1=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803D5278[];
extern int lbl_803D6A94[];
extern int lbl_80405F88;
void fn_8020973C(char*);
float fn_8018D424(float);
void fn_801E2320(char*, float);
float fn_801CDFCC(int*, float, float);
int fn_801CDEFC(int*, int, int);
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
            float a = fn_8018D424(ph + ph);
            float k = 3.0f;
            float b = fn_8018D424(F(float, o, 0x528) * k);
            fn_801E2320(o, (a + b) * 0.15f + F(float, o, 0x520));
            if (!(F(float, o, 0x52c) > 0.0f)) {
                F(float, o, 0x52c) = fn_801CDFCC(&lbl_80405F88, 1.0f, k);
                if (fn_801CDEFC(&lbl_80405F88, 0, 10) <= 4) F(float, o, 0x530) = k;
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
// ppcdiff-run: PPC_POKE=a1+0x4f4=0x92600000,0x92600004=4,a1+0x80=0x92610000,0x92610094=0x92620000,0x9262000c=5,0x803D6A94=5,0x803D5278=0x3d4ccccd,a1+0x528=0,a1+0x520=0x3f800000,a1+0x52c=0x3f000000,a1+0x4ec=4,a1+0x4f8=3 PPC_RET=fn_800B653C=2
// ppcdiff-run: PPC_POKE=a1+0x4f4=0x92600000,0x92600004=4,a1+0x80=0x92610000,0x92610094=0x92620000,0x9262000c=5,0x803D6A94=5,0x803D5278=0x3d4ccccd,a1+0x528=0,a1+0x520=0x3f800000,a1+0x52c=0,a1+0x4ec=4,a1+0x4f8=0 PPC_RET=fn_801CDEFC=3
// ppcdiff-run: PPC_POKE=a1+0x4f4=0x92600000,0x92600004=4,a1+0x80=0x92610000,0x92610094=0x92620000,0x9262000c=5,0x803D6A94=5,0x803D5278=0x3d4ccccd,a1+0x528=0,a1+0x520=0x3f800000,a1+0x52c=0xbf800000,a1+0x4ec=3,a1+0x4f8=3 PPC_RET=fn_801CDEFC=7
// ppcdiff-run: PPC_POKE=a1+0x4f4=0x92600000,0x92600004=4,a1+0x80=0x92610000,0x92610094=0x92620000,0x9262000c=5,0x803D6A94=5,0x803D5278=0x3d4ccccd,a1+0x528=0,a1+0x520=0x3f800000,0x9262000c=6,a1+0x4ec=4,a1+0x4f8=3 PPC_RET=fn_800B653C=0
// ppcdiff-run: PPC_POKE=a1+0x4f4=0x92600000,0x92600004=4,a1+0x80=0x92610000,0x92610094=0x92620000,0x9262000c=5,0x803D6A94=5,0x803D5278=0x3d4ccccd,a1+0x528=0,a1+0x520=0x3f800000,0x92600004=0,a1+0x4ec=4,a1+0x4f8=3 PPC_RET=fn_800B653C=0
