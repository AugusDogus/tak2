#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
extern float lbl_803466C8[];
void fn_8009B680(void*);
void fn_8023AF58(void*, float);
}

// Script (object): fn_8009B680 then fn_8023AF58(object, const).
extern "C" void fn_80014EE0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    if (o) {
        fn_8009B680(o);
        fn_8023AF58(o, lbl_803466C8[0]);
    }
}
