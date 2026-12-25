#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

}

// Script (object): push object +0x34c -> +0 -> +0.
extern "C" void Missile__GetWeaponID(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    ts_PushInt(a, b, F(int, F(char*, F(char*, o, 0x34c), 0), 0));
}
