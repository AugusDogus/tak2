#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037A940[];       // 1.0
extern char lbl_8037A924[];              // float format
int sprintf(char*, const char*, ...);   // sprintf
}
// Format a scaled float: target / scale.
extern "C" char* VarReal__GetAsString(char* v, char* buf)
{
    if (F(int, v, 0) & 2) return 0;
    float f;
    if (F(float, v, 0x48) != lbl_8037A940[0]) f = *F(float*, v, 0x40) / F(float, v, 0x48);
    else f = *F(float*, v, 0x40);
    sprintf(buf, lbl_8037A924, f);
    return buf;
}
