extern "C" {

float fn_8018D25C(float x);
extern const float lbl_80406F88;

float fn_80280E64(float x) {
    float r = fn_8018D25C(x * lbl_80406F88);
    return r * r;
}

}
