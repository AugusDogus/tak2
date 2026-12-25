extern "C" { void* ts_PopActor(void*, void*, int); float ts_PopFloat(void*, void*); int fn_801E4CF0(void*, float); }
extern "C" void Mover__MoverSetStepupHeight(void* a, void* b) {
    void* o = ts_PopActor(a, b, 0);
    fn_801E4CF0(o, ts_PopFloat(a, b));
}
