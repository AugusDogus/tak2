extern "C" { void* fn_801B8040(int, int, int, int); void fn_801B83D8(void*); }
extern "C" int fn_801B7C58(int a, int b) {
    void* p = fn_801B8040(a, b, 0, 0);
    if (!p) return 0;
    fn_801B83D8(p);
    return 1;
}
