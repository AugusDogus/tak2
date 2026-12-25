#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);  // script object argument
void ts_PushInt(void*, void*, int);
}

// Script (object): bit 0 of the object's actor flags (+0x80 -> +0x2).
extern "C" void Simple__GetHiddenFromActor(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    ts_PushInt(a, b, F(unsigned short, F(char*, o, 0x80), 0x2) & 1);
}
