#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037A93C[];       // 1.0
double atof(const char*);         // atof
}
// Parse a scaled float: target = value * scale (+0x48), inverse target = 1 / target.
extern "C" int VarReal__SetFromString(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    if (F(float, v, 0x48) == lbl_8037A93C[0]) *F(float*, v, 0x40) = atof(s);
    else *F(float*, v, 0x40) = (float)atof(s) * F(float, v, 0x48);
    *F(float*, v, 0x44) = lbl_8037A93C[0] / *F(float*, v, 0x40);
    return 1;
}
