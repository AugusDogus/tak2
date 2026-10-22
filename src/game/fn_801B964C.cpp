extern "C" {
extern int lbl_80405624; extern char lbl_803D48C0[];
int DVDReadAsyncPrio(void*, void*, int, int, void*, int);
void* memcpy(...); void DCStoreRange(void*, int); int fn_801B97B0(int, int);
void fn_801B964C(int, char*);
}
extern "C" void fn_801B964C(int result, char* cb) {
    int* s = *(int**)(cb + 0x2c);
    if (result < 0) {
        s[5] = 0;
        if (result == -3) return;
        int st = fn_801B97B0(result, 3);
        lbl_80405624 = st;
        s[7] = st;
        return;
    }
    int rem = s[0x1a];
    if (rem != 0) {
        DVDReadAsyncPrio(cb, lbl_803D48C0, 0x20, s[1] + s[0x19], (void*)fn_801B964C, 2);
        s[0x1a] = 0;
        return;
    }
    int a = s[0x19];
    int n = s[4];
    if (a != n) {
        char* dst = (char*)s[3] + a;
        int len = n - a;
        memcpy(dst, lbl_803D48C0, len);
        DCStoreRange(dst, len);
    }
    s[5] = rem;
    lbl_80405624 = rem;
    s[7] = rem;
}
