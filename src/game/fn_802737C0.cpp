extern "C" {
extern unsigned char lbl_803780A5[];      // ctype flags (+1), bit 0 = upper case
}
static inline int Lower(int c) { if (*(c + lbl_803780A5) & 1) c += 0x20; return c; }
// Compare paths ignoring case, '/' equal to '\\'; <0, 0, >0.
extern "C" int fn_802737C0(const char* a, const char* b)
{
    while (*a && *b) {
        char ca = Lower(*a);
        char cb = Lower(*b);
        if (ca == '/') ca = '\\';
        if (cb == '/') cb = '\\';
        if (ca < cb) return -1;
        if (ca > cb) return 1;
        a++;
        b++;
    }
    if (*a < *b) return -1;
    return *a > *b;
}
