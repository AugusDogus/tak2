#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AA24[];              // matrix format (first form)
extern char lbl_8037AA50[];              // matrix format (second form)
int fn_8018E730(const char*, const char*, ...);   // sscanf
}
// Parse a 3x3 matrix (9 floats, either format) into the variable's target.
extern "C" int fn_801C5C2C(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    float m[9];
    if (fn_8018E730(s, lbl_8037AA24, &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8]) == 9 ||
        fn_8018E730(s, lbl_8037AA50, &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8]) == 9) {
        F(float*, v, 0x40)[0] = m[0];
        F(float*, v, 0x40)[1] = m[1];
        F(float*, v, 0x40)[2] = m[2];
        F(float*, v, 0x40)[3] = m[3];
        F(float*, v, 0x40)[4] = m[4];
        F(float*, v, 0x40)[5] = m[5];
        F(float*, v, 0x40)[6] = m[6];
        F(float*, v, 0x40)[7] = m[7];
        F(float*, v, 0x40)[8] = m[8];
        return 1;
    }
    return 0;
}
