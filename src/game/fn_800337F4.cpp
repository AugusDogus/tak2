// Copy the quoted text of src into dst (at most max chars), always terminated.
extern "C" void fn_800337F4(void* self, char* dst, char* src, int max) {
    if (!src) return;
    int n = 0;
    int inq = 0;
    for (int i = 0; src[i]; i++) {
        if (inq) {
            if (src[i] == '"') inq = 0;
            else if (n < max) dst[n++] = src[i];
        } else if (src[i] == '"') {
            inq = 1;
        }
    }
    if (n > 0) {
        if (n < max) {
            dst[n] = 0;
            return;
        }
        dst[n - 1] = 0;
        return;
    }
    dst[0] = 0;
}
