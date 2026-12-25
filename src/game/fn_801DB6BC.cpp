extern "C" { void* ts_PopActor(void*, void*, int); float ts_PopFloat(void*, void*); void fn_80206BCC(void*, float); }
extern "C" void Actor__SetAlpha(void* a, void* b) {
    void* o = ts_PopActor(a, b, 0);
    fn_80206BCC(o, ts_PopFloat(a, b));
}
