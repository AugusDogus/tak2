#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;              // game globals
extern char* lbl_80404EDC;              // globals 2
extern char* lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
extern void* lbl_80390A54[];
void fn_8005574C(void*, void*, int);
void fn_800557AC(void*);
}

// Script (id, on, unused f): start (on == 1) or stop the global effect id.
extern "C" void fn_8001C17C(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int on = fn_802AB650(a, b) == 1;
    fn_802AB6B8(a, b);
    if (id) {
        if (on) fn_8005574C(lbl_80404EDC + 0x516c, lbl_80390A54[id], 1);
        else fn_800557AC(lbl_80404EDC + 0x516c);
    }
}
