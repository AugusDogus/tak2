extern "C" { void* fn_80264414(void*, void*); void fn_8026791C(void*, void*); }
extern "C" int fn_802641E4(void* a, void* b, void* c) {
    void* x = fn_80264414(a, b);
    if (!x) return 0;
    fn_8026791C(x, c);
    return 1;
}
