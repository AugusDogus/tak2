#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_8040572C;              // camera
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_8021467C(void*, int);          // camera mode object by id
void fn_80103000(void*, int);
void fn_80103444(void*, int);
void fn_80103520(void*, void*);
void fn_8010329C(void*);
void fn_80066AC8(void*, int);
}

// Script (on, v, object, notify): start (on) or stop camera mode 0xd on the object; with
// notify == 1 also toggle fn_80066AC8.
extern "C" void fn_800177B8(char* a, void* b) {
    int on = fn_802AB650(a, b);
    int v = fn_802AB650(a, b);
    char* o = fn_801D5FBC(a, b, 0);
    int notify = fn_802AB650(a, b) == 1;
    char* c = fn_8021467C(lbl_8040572C + 0x70, 0xd);
    if (on) {
        fn_80103000(c, 2);
        fn_80103444(c, v);
        fn_80103520(c, o + 0x34);
        if (notify) fn_80066AC8(lbl_80404F64, 0);
    } else {
        fn_8010329C(c);
        if (notify) fn_80066AC8(lbl_80404F64, 1);
    }
}
