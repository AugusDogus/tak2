struct V3 { float x, y, z; };
union FB { float f; unsigned u; };
extern "C" {
extern float lbl_8037ED64[];
extern float lbl_8037ED68[];
float fn_8018CF54(float);
int fn_8020EE2C(void*, V3*, int, int, int);
}
extern "C" int fn_8020EC80(float* o, V3* in, int a, int b, int c)
{
    V3 v = *in;
    V3 sq;
    sq.x = v.x * v.x;
    sq.y = v.y * v.y;
    sq.z = v.z * v.z;
    FB len;
    FB one;
    len.f = fn_8018CF54(sq.x + sq.y + sq.z);
    one.f = lbl_8037ED64[0];
    unsigned ea = (len.u << 1) >> 24;
    int tiny;
    if (ea != 0) {
        unsigned eb = (one.u << 1) >> 24;
        tiny = eb >= ea + 0x7f;
    } else {
        tiny = 1;
    }
    int ok;
    if (tiny) {
        ok = 0;
    } else {
        float k = lbl_8037ED64[0] / len.f;
        V3 n;
        n.x = v.x * k;
        n.z = v.z * k;
        n.y = v.y * k;
        v = n;
        ok = 1;
    }
    if (ok)
        return fn_8020EE2C(o, &v, a, b, c);
    o[0] = lbl_8037ED64[0];
    o[15] = lbl_8037ED64[0];
    o[14] = lbl_8037ED68[0];
    o[1] = lbl_8037ED68[0];
    o[2] = lbl_8037ED68[0];
    o[3] = lbl_8037ED68[0];
    o[4] = lbl_8037ED68[0];
    o[5] = lbl_8037ED64[0];
    o[6] = lbl_8037ED68[0];
    o[7] = lbl_8037ED68[0];
    o[8] = lbl_8037ED68[0];
    o[9] = lbl_8037ED68[0];
    o[10] = lbl_8037ED64[0];
    o[11] = lbl_8037ED68[0];
    o[12] = lbl_8037ED68[0];
    o[13] = lbl_8037ED68[0];
    return 0;
}
