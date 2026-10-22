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
}

// Script (slot): destroy the script meter in slot.
extern "C" void fn_8002CD70(char* a, void* b) {
    int s = fn_802AB650(a, b);
    if (lbl_80390DDC[s]) {
        fn_800641B4(lbl_80390DDC[s], 3);
        lbl_80390DDC[s] = 0;
    }
}
