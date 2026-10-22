extern "C" void fn_80033BBC(void*, int);

// Constructor: reset with full clear.
extern "C" void* fn_80033B20(void* p) {
    fn_80033BBC(p, 1);
    return p;
}
