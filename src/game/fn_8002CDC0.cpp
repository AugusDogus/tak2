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
void fn_8006462C(char*);
}

// Script (value, slot): set the script meter's value (+0x2c) and redraw.
extern "C" void Hud__UpdateEnemyHealthBar(char* a, void* b) {
    float v = ts_PopFloat(a, b);
    int s = ts_PopInt(a, b);
    if (lbl_80390DDC[s]) {
        F(float, lbl_80390DDC[s], 0x2c) = v;
        fn_8006462C(lbl_80390DDC[s]);
    }
}
