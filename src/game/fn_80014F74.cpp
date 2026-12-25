#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void fn_8009BE7C(void*);
}

// Script (object): fn_8009BE7C(object).
extern "C" void Pickup__Enable(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if (o) fn_8009BE7C(o);
}
