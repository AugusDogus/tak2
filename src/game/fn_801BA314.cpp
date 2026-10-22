extern "C" unsigned fn_801BA314(unsigned a) {
    unsigned r = 8;
    if (r >= a) return r;
    do { r = r << 1; } while (r < a);
    return r;
}
