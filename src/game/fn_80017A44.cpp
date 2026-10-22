extern "C" {
extern char* lbl_8040572C;              // camera
float fn_802AB6B8(void*, void*);
char* fn_8021467C(void*, int);          // camera mode object by id
void fn_800FED0C(void*, int);
void fn_800FE91C(void*, int, float);
}

// Script (f): adjust camera mode 0xa with f, then fn_800FED0C(mode, 1).
extern "C" void fn_80017A44(char* a, void* b) {
    float f = fn_802AB6B8(a, b);
    char* c = fn_8021467C(lbl_8040572C + 0x70, 0xa);
    fn_800FE91C(c, 0, f);
    fn_800FED0C(c, 1);
}
