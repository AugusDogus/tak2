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
char* fn_80064140(void*);               // meter ctor
int dblLoad(const char*, int, int); // load database
void fn_800644B4(char*, int, float, float, float, float);
extern char lbl_803469CC[];             // "worlds\\d_phnx\\meters.dbl"
}

// Script (id, x, y, w, h, slot): (re)create the script meter in slot from meters.dbl.
extern "C" void Hud__InitializeEnemyHealthBar(char* a, void* b) {
    int id = ts_PopInt(a, b);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float w = ts_PopFloat(a, b);
    float h = ts_PopFloat(a, b);
    int s = ts_PopInt(a, b);
    if (lbl_80390DDC[s]) fn_800641B4(lbl_80390DDC[s], 3);
    lbl_80390DDC[s] = fn_80064140(Heap_New(0x3c));
    F(int, lbl_80390DDC[s], 0) = dblLoad(lbl_803469CC, 0, 0);
    fn_800644B4(lbl_80390DDC[s], id, x, y, w, h);
}
