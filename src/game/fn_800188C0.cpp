extern "C" { void* ts_PopActor(void*, void*, int); float ts_PopFloat(void*, void*); void fn_80115A54(void*, float); }
extern "C" void Avatar__SetHealth(void* a, void* b) {
    void* o = ts_PopActor(a, b, 0);
    fn_80115A54(o, ts_PopFloat(a, b));
}
