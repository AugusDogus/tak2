extern "C" { void* fn_80264414(void*, void*); void fn_802678B0(void*, void*); }
extern "C" int fn_80264154(void* a, void* b, void* c) {
    void* x = fn_80264414(a, b);
    if (!x) return 0;
    fn_802678B0(x, c);
    return 1;
}
