// 3x4 transpose of a 4x4 matrix (row vectors to GX column form).
extern "C" void Matrix__ToGXMtx(const float (*s)[4], float (*d)[4])
{
    d[0][0] = s[0][0];
    d[0][1] = s[1][0];
    d[0][2] = s[2][0];
    d[0][3] = s[3][0];
    d[1][0] = s[0][1];
    d[1][1] = s[1][1];
    d[1][2] = s[2][1];
    d[1][3] = s[3][1];
    d[2][0] = s[0][2];
    d[2][1] = s[1][2];
    d[2][2] = s[2][2];
    d[2][3] = s[3][2];
}
