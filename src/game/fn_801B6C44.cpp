extern "C" float fn_8018CF54(float);
extern "C" float fn_801B6C44(float y0, float y1, float vy, float g) {
    float ng = -g;
    float dy = y1 - y0;
    float disc = vy * vy - (ng + ng) * dy;
    if (disc < 0.0f) return 0.0f;
    return (vy + fn_8018CF54(disc)) / ng;
}
