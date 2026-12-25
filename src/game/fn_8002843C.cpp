#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
char* CAvatar_GetMount(void*);
}

// Script (holder, object): 1 if the holder is in weapon mode 4 holding the object.
extern "C" void Planetarium__IsRidingCannon(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    char* t = ts_PopActor(a, b, 1);
    int r = 0;
    if (F(int, o, 0x32c) == 4) r = CAvatar_GetMount(F(void*, o, 0x41c)) == t;
    ts_PushInt(a, b, r);
}
