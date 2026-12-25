extern "C" unsigned short fn_80282EC0(unsigned x)
{
    int started = 0;
    unsigned short idx = 0;
    unsigned short res = 0;
    unsigned bits = 32;
    for (unsigned short cnt = 0; cnt < bits; cnt++) {
        if ((x & 1) == 0) {
            if (!started) {
                res = idx;
                started = 1;
            }
        } else {
            idx++;
            if (started) res = cnt + 1;
        }
        x >>= 1;
    }
    return res;
}
