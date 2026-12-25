#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void fn_8009B6CC(void*);
}

// Script (object): fn_8009B6CC(object).
extern "C" void Pickup__SpawnedByJar(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    if (o) fn_8009B6CC(o);
}
