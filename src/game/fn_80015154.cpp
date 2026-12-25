#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void* fn_80287730(int);
int Emitter__SetEmitRate(void*, float, int);
}

// Script (id, f): Emitter__SetEmitRate(fn_80287730(id), f, 0) for a nonzero id.
extern "C" void Attacher__EmitterUpdateDelay(char* a, void* b) {
    int id = ts_PopInt(a, b);
    float f = ts_PopFloat(a, b);
    if (id) Emitter__SetEmitRate(fn_80287730(id), f, 0);
}
