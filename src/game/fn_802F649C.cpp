extern "C" { extern const float lbl_8038A568[]; extern const float lbl_8038A56C[]; extern float lbl_80406388; extern float lbl_8040638C; extern float lbl_80404870[16]; extern short lbl_80404830[32]; }
extern "C" void fn_802F649C(int n, float f) {
    float k = lbl_8038A568[0];
    float inv = lbl_8038A56C[0] / (f * k);
    float fn_ = (float)n;
    lbl_80406388 = f;
    lbl_8040638C = inv;
    for (int i = 0; i < 16; i++) lbl_80404870[i] = (float)i * k * fn_;
    for (int i = 31; i >= 0; i--) lbl_80404830[i] = i;
}
