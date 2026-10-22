// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern float lbl_80384150[];
extern float lbl_80384154[];
extern float lbl_80384158[];
extern float lbl_8038415C[];
extern float lbl_80384168[];
extern float lbl_8038416C[];
extern int lbl_8040605C;
float fn_801CDFCC(int*, float, float);
}
extern "C" float fn_802A5174(int a, float v) {
    if (a) {
        float r = fn_801CDFCC(&lbl_8040605C, lbl_80384150[0], lbl_80384154[0]);
        if (a == 0xff) {
            v = v * r;
        } else if (v >= lbl_80384158[0]) {
            v = v * lbl_8038415C[0] * (float)a * r + v;
            if (!(v > lbl_80384158[0])) v = lbl_80384168[0];
        } else {
            v = v * lbl_8038415C[0] * (float)a * r + v;
            if (!(v < lbl_80384158[0])) v = lbl_8038416C[0];
        }
    }
    return v;
}
