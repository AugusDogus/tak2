extern "C" { void* fn_80264414(void*, void*); void fn_802678D4(void*, void*); }
extern "C" int fn_8026419C(void* a, void* b, void* c) {
    void* x = fn_80264414(a, b);
    if (!x) return 0;
    fn_802678D4(x, c);
    return 1;
}
