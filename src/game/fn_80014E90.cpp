#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);

}

// Script (object, f): set the object's +0x5d0 float.
extern "C" void Pickup__SetMagnetDelay(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    float f = ts_PopFloat(a, b);
    if (o) F(float, o, 0x5d0) = f;
}
