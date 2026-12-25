#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void fn_8009A874(void*, int);
}

// Script (object, on, f): fn_8009A874(object, on); when off, also set its +0x534 float.
extern "C" void Pickup__SetStationary(char* a, void* b) {
    int on = 1;
    char* o = ts_PopActor(a, b, 1);
    if (!ts_PopInt(a, b)) on = 0;
    float f = ts_PopFloat(a, b);
    if (o) {
        fn_8009A874(o, on);
        if (!on) F(float, o, 0x534) = f;
    }
}
