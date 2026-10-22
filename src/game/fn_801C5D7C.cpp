#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AA70[];              // matrix format
int fn_8018E650(char*, const char*, ...);   // sprintf
}
// Format the matrix variable (16 floats).
extern "C" char* fn_801C5D7C(char* v, char* buf)
{
    if (F(int, v, 0) & 2) return 0;
    float* t = F(float*, v, 0x40);
    fn_8018E650(buf, lbl_8037AA70, t[0], t[1], t[2], t[3], t[4], t[5], t[6], t[7], t[8]);
    return buf;
}
