#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);

void fn_802A4D0C(int, int);
}

// Script (object): stop the object's glow effect and clear +0x6744.
extern "C" void BolasDeleteSwoosh(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if (F(int, o, 0x6748)) fn_802A4D0C(F(int, o, 0x6748), 1);
    if (F(int, o, 0x6744)) F(int, o, 0x6744) = 0;
}
