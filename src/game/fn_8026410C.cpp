extern "C" { void* fn_80264414(void*, void*); void fn_80267888(void*, void*); }
extern "C" int fn_8026410C(void* a, void* b, void* c) {
    void* x = fn_80264414(a, b);
    if (!x) return 0;
    fn_80267888(x, c);
    return 1;
}
