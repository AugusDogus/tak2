extern "C" { void* fn_801D5FBC(void*, void*, int); float fn_802AB6B8(void*, void*); void fn_80206BCC(void*, float); }
extern "C" void fn_801DB6BC(void* a, void* b) {
    void* o = fn_801D5FBC(a, b, 0);
    fn_80206BCC(o, fn_802AB6B8(a, b));
}
