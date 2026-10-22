#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

extern char* lbl_80390DDC[];          // script meters by slot
void fn_800641B4(void*, int);           // meter dtor
char* fn_80064140(void*);               // meter ctor
int fn_80273AA0(const char*, int, int); // load database
void fn_800644B4(char*, int, float, float, float, float);
extern char lbl_803469CC[];             // "worlds\\d_phnx\\meters.dbl"
}

// Script (id, x, y, w, h, slot): (re)create the script meter in slot from meters.dbl.
extern "C" void fn_8002CC68(char* a, void* b) {
    int id = fn_802AB650(a, b);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float w = fn_802AB6B8(a, b);
    float h = fn_802AB6B8(a, b);
    int s = fn_802AB650(a, b);
    if (lbl_80390DDC[s]) fn_800641B4(lbl_80390DDC[s], 3);
    lbl_80390DDC[s] = fn_80064140(fn_801BB8D8(0x3c));
    F(int, lbl_80390DDC[s], 0) = fn_80273AA0(lbl_803469CC, 0, 0);
    fn_800644B4(lbl_80390DDC[s], id, x, y, w, h);
}
