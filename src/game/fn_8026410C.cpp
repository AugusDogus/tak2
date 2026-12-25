extern "C" { void* Sfx3DPlayer__GetVoice(void*, void*); void Voice3D__SetStaticPosition(void*, void*); }
extern "C" int fn_8026410C(void* a, void* b, void* c) {
    void* x = Sfx3DPlayer__GetVoice(a, b);
    if (!x) return 0;
    Voice3D__SetStaticPosition(x, c);
    return 1;
}
