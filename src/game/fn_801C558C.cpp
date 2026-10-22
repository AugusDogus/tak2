#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037A934[];       // 1.0
extern const float lbl_8037A938[];       // pi/180
extern char lbl_8037A640[];              // "real"
extern char lbl_8037A650[];              // "deg"
extern char lbl_8037A668[];              // "*%g"
extern char lbl_803D52E8[];              // unit name buffer
int fn_8018E650(char*, const char*, ...);   // sprintf
}
// Unit name of a scaled float variable: "real", "deg" or "*<scale>".
extern "C" char* fn_801C558C(char* v)
{
    float k = F(float, v, 0x48);
    if (k == lbl_8037A934[0]) return lbl_8037A640;
    if (k == lbl_8037A938[0]) {
        fn_8018E650(lbl_803D52E8, lbl_8037A650);
        return lbl_803D52E8;
    }
    fn_8018E650(lbl_803D52E8, lbl_8037A668, k);
    return lbl_803D52E8;
}
