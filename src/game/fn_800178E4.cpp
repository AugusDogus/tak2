extern "C" {
extern char* lbl_8040572C;              // camera
float fn_802AB6B8(void*, void*);
char* fn_8021467C(void*, int);          // camera mode object by id
void fn_800FED0C(void*, int);
extern float lbl_80346770[];
void fn_800FE714(void*, int, float, float);
}

// Script (f): adjust camera mode 0xa with f, then fn_800FED0C(mode, 1).
extern "C" void fn_800178E4(char* a, void* b) {
    float f = fn_802AB6B8(a, b);
    char* c = fn_8021467C(lbl_8040572C + 0x70, 0xa);
    fn_800FE714(c, 0, f, lbl_80346770[0]);
    fn_800FED0C(c, 1);
}
