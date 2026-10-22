extern "C" unsigned short fn_80282EC0(unsigned x)
{
    int started = 0;
    unsigned short idx = 0;
    unsigned short res = 0;
    int cnt = 0;
    do {
        if ((x & 1) == 0) {
            cnt++;
            if (!started) {
                res = idx;
                started = 1;
            }
        } else {
            idx++;
            cnt++;
            if (started) res = cnt;
        }
        x >>= 1;
    } while ((unsigned short)cnt < 32);
    return res;
}
