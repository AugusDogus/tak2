extern "C" {

float cosf(float x);
extern const float lbl_80406F88;

float fn_80280E64(float x) {
    float r = cosf(x * lbl_80406F88);
    return r * r;
}

}
