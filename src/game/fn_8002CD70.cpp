#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

extern char* lbl_80390DDC[];          // script meters by slot
void fn_800641B4(void*, int);           // meter dtor
}

// Script (slot): destroy the script meter in slot.
extern "C" void Hud__DeleteEnemyHealthBar(char* a, void* b) {
    int s = ts_PopInt(a, b);
    if (lbl_80390DDC[s]) {
        fn_800641B4(lbl_80390DDC[s], 3);
        lbl_80390DDC[s] = 0;
    }
}
