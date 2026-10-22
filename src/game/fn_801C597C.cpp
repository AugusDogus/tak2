#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A970[];              // matrix format (first form)
extern char lbl_8037A9B4[];              // matrix format (second form)
int fn_8018E730(const char*, const char*, ...);   // sscanf
}
// Parse a 4x4 matrix (16 floats, either format) into the variable's target.
extern "C" int fn_801C597C(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    float m[16];
    if (fn_8018E730(s, lbl_8037A970, &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8], &m[9], &m[10], &m[11], &m[12], &m[13], &m[14], &m[15]) == 16 ||
        fn_8018E730(s, lbl_8037A9B4, &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8], &m[9], &m[10], &m[11], &m[12], &m[13], &m[14], &m[15]) == 16) {
        F(float*, v, 0x40)[0] = m[0];
        F(float*, v, 0x40)[1] = m[1];
        F(float*, v, 0x40)[2] = m[2];
        F(float*, v, 0x40)[3] = m[3];
        F(float*, v, 0x40)[4] = m[4];
        F(float*, v, 0x40)[5] = m[5];
        F(float*, v, 0x40)[6] = m[6];
        F(float*, v, 0x40)[7] = m[7];
        F(float*, v, 0x40)[8] = m[8];
        F(float*, v, 0x40)[9] = m[9];
        F(float*, v, 0x40)[10] = m[10];
        F(float*, v, 0x40)[11] = m[11];
        F(float*, v, 0x40)[12] = m[12];
        F(float*, v, 0x40)[13] = m[13];
        F(float*, v, 0x40)[14] = m[14];
        F(float*, v, 0x40)[15] = m[15];
        return 1;
    }
    return 0;
}
