extern "C" float sqrtf(float);
extern "C" float fn_801B6C00(float y0, float y1, float g) {
    float z = 0.0f;
    float dy = y1 - y0;
    if (dy > z) {
        float ng = -g;
        return sqrtf((ng + ng) * dy);
    }
    return z;
}
