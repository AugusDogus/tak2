#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037A940[];       // 1.0
extern char lbl_8037A924[];              // float format
int fn_8018E650(char*, const char*, ...);   // sprintf
}
// Format a scaled float: target / scale.
extern "C" char* fn_801C56B4(char* v, char* buf)
{
    if (F(int, v, 0) & 2) return 0;
    float f;
    if (F(float, v, 0x48) != lbl_8037A940[0]) f = *F(float*, v, 0x40) / F(float, v, 0x48);
    else f = *F(float*, v, 0x40);
    fn_8018E650(buf, lbl_8037A924, f);
    return buf;
}
