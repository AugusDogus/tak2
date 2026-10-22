#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
void* fn_8021467C(void*, int);          // camera mode object by id

void fn_80103000(void*, int);
}

// Script (v): fn_80103000(camera 0 mode 13, v).
extern "C" void fn_80025E24(char* a, void* b) {
    void* m = fn_8021467C(lbl_8040572C + 0x70, 0xd);
    fn_80103000(m, fn_802AB650(a, b));
}
