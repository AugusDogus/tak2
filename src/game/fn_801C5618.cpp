#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037A93C[];       // 1.0
double fn_8018F6F8(const char*);         // atof
}
// Parse a scaled float: target = value * scale (+0x48), inverse target = 1 / target.
extern "C" int fn_801C5618(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    if (F(float, v, 0x48) == lbl_8037A93C[0]) *F(float*, v, 0x40) = fn_8018F6F8(s);
    else *F(float*, v, 0x40) = (float)fn_8018F6F8(s) * F(float, v, 0x48);
    *F(float*, v, 0x44) = lbl_8037A93C[0] / *F(float*, v, 0x40);
    return 1;
}
