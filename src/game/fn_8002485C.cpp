#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);

int fn_80106BA0(void*, int, int, float, float);
}

// Script (id, v0, v1, mode): fn_80106BA0(globals + 0x3600, id, mode, v0, v1).
extern "C" void FlexibleCamera__AddBehavior(char* a, void* b) {
    int id = ts_PopInt(a, b);
    float v0 = ts_PopFloat(a, b);
    float v1 = ts_PopFloat(a, b);
    int m = ts_PopInt(a, b);
    fn_80106BA0(gWorld + 0x3600, id, m, v0, v1);
}
