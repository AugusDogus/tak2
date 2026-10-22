#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;              // game globals
extern char* lbl_80404EDC;              // globals 2
extern int lbl_803D5298[];
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
int fn_8005383C(void*, const char*);    // level index by name
extern char lbl_803468B4[];             // "EntryPoint%d"
int fn_8018E650(char*, const char*, ...);   // sprintf
void fn_80054B70(void*, int, const char*);
}

// Script (level name, n): fn_80054B70(level table, level, "EntryPoint<n>").
extern "C" void fn_8001BB60(char* a, void* b) {
    int own;
    char* level = fn_802AB73C(a, b, &own);
    char buf[0x20];
    fn_8018E650(buf, lbl_803468B4, fn_802AB650(a, b));
    char* g = lbl_80404EDC;
    fn_80054B70(g + 0x15c, fn_8005383C(g, level), buf);
    if (own && level) delete[] level;
}
