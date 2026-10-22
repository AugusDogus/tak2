extern "C" { void* fn_801D5FBC(void*, void*, int); float fn_802AB6B8(void*, void*); void fn_80115A54(void*, float); }
extern "C" void fn_800188C0(void* a, void* b) {
    void* o = fn_801D5FBC(a, b, 0);
    fn_80115A54(o, fn_802AB6B8(a, b));
}
