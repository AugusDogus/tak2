// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_804055E0; extern int lbl_804055E4; extern int lbl_804055F4;
void* fn_801B81A8(void*, int, int);
void fn_801B8450(void*, void*);
void* fn_801B8528(void*, void*);
void* fn_801B82E0(void*, void*, int);
void fn_801B8EDC(void*);
}
// Find or open the stream entry `name` in the pool (or in `owner`), honouring the lookup mode.
extern "C" void* fn_801B8040(char* owner, void* name, int b, int flags) {
    int forced = 0;
    char* o = owner;
    int mode;
    if (o) {
        if (F(int, o, 0x20)) forced = 1;
        if (F(int, o, 0x4) == 3) mode = lbl_804055F4;
        else mode = F(int, o, 0x4);
    } else {
        mode = lbl_804055F4;
    }
    if (forced) mode = 2;
    if (mode == 0) {
        void* r = fn_801B81A8(name, b, flags);
        if (r) return r;
    }
    char key[0x80];
    fn_801B8450(name, key);
    void* found;
    if (owner) {
        found = fn_801B8528(owner, key);
    } else {
        int i = 0;
        found = 0;
        for (; i < lbl_804055E4; ) {
            char* p = lbl_804055E0 + i * 0x28;
            o = p;
            if (!(F(unsigned, p, 0) & 0x1000)) found = fn_801B8528(p, key);
            i++;
            if (i >= lbl_804055E4) break;
            if (found) break;
        }
    }
    if (!found) {
        if (mode == 1) {
            void* r = fn_801B81A8(name, b, flags);
            if (r) return r;
        }
        return 0;
    }
    char* e = (char*)fn_801B82E0(o, found, b);
    if (e) {
        F(int, e, 0x8) = flags;
        fn_801B8EDC(name);
    }
    return e;
}
