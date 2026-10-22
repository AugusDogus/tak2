extern "C" int fn_80190E70(const char* s);
extern "C" void fn_80260AC8(void* o, char* p, char* out) {
    int n = fn_80190E70(p) - 1;
    if (n > 0) {
        while (n > 0 && p[n] != 0x5c) n--;
    }
    if (p[n] == 0x5c) n++;
    char c = p[n];
    int i = 0;
    while (c != 0 && c != 0x2e) {
        out[i] = c;
        n++;
        c = p[n];
        i++;
    }
    out[i] = 0;
}
