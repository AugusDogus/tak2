#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AA70[];              // matrix format
int sprintf(char*, const char*, ...);   // sprintf
}
// Format the matrix variable (16 floats).
extern "C" char* VarMatrix3__GetAsString(char* v, char* buf)
{
    if (F(int, v, 0) & 2) return 0;
    float* t = F(float*, v, 0x40);
    sprintf(buf, lbl_8037AA70, t[0], t[1], t[2], t[3], t[4], t[5], t[6], t[7], t[8]);
    return buf;
}
