#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);

void fn_80106D1C(void*, int, float);
}

// Script (value, id): fn_80106D1C(globals + 0x3600, id, value).
extern "C" void FlexibleCamera__RemoveAllBehaviors(char* a, void* b) {
    float v = ts_PopFloat(a, b);
    int id = ts_PopInt(a, b);
    fn_80106D1C(gWorld + 0x3600, id, v);
}
