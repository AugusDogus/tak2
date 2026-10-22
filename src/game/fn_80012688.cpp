#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D55F4[];             // settings/ini reader
char* fn_802AB73C(void*, void*, int*);
void fn_801E1DF8(void*, int, int);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);   // select section
char* fn_801E1E58(void*, const char*, int);  // lookup key
int fn_801E1E04(void*, const char*, int);    // lookup key as int
int fn_8018F71C(const char*);           // atoi
int fn_8018E730(const char*, const char*, ...);  // sscanf
int fn_80190E70(const char*);           // strlen
char* fn_80190DEC(char*, const char*);  // strcpy
char* fn_801BA0CC(int, int);            // aligned alloc
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_802AB5E4(void*, void*, const char*, int, int);  // return string (owned flag)
extern char lbl_80346634[];             // "%f"
extern float lbl_80346638;              // 0.0f
extern char lbl_80404DF8[];             // ""
}
static inline void Open(char* a, const char* section) {
    fn_801E1DF8(lbl_803D55F4, F(int, F(char*, a, 0xc8), 0x1b4), 0);
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, section);
}

// Script (key, section): settings value as an int via atoi (0 if missing). Both strings share
// one own flag, as in the original.
extern "C" void fn_80012688(char* a, void* b) {
    int own;
    char* key = fn_802AB73C(a, b, &own);
    char* section = fn_802AB73C(a, b, &own);
    Open(a, section);
    char* r = fn_801E1E58(lbl_803D55F4, key, 0);
    int v;
    if (r) v = fn_8018F71C(r);
    else v = 0;
    if (own) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    fn_802AB564(a, b, v);
}
