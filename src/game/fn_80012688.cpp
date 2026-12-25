#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gAttrReader[];             // settings/ini reader
char* ts_PopString(void*, void*, int*);
void fn_801E1DF8(void*, int, int);
void fn_801E1DFC(void*);
void AttribReader_BeginSection(void*, const char*);   // select section
char* Attr_ReadString(void*, const char*, int);  // lookup key
int Attr_ReadInt(void*, const char*, int);    // lookup key as int
int atoi(const char*);           // atoi
int sscanf(const char*, const char*, ...);  // sscanf
int strlen(const char*);           // strlen
char* strcpy(char*, const char*);  // strcpy
char* MemAlloc(int, int);            // aligned alloc
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void ScriptPushPointer(void*, void*, const char*, int, int);  // return string (owned flag)
extern char lbl_80346634[];             // "%f"
extern float lbl_80346638;              // 0.0f
extern char lbl_80404DF8[];             // ""
}
static inline void Open(char* a, const char* section) {
    fn_801E1DF8(gAttrReader, F(int, F(char*, a, 0xc8), 0x1b4), 0);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, section);
}

// Script (key, section): settings value as an int via atoi (0 if missing). Both strings share
// one own flag, as in the original.
extern "C" void Simple__GetRadioSelection(char* a, void* b) {
    int own;
    char* key = ts_PopString(a, b, &own);
    char* section = ts_PopString(a, b, &own);
    Open(a, section);
    char* r = Attr_ReadString(gAttrReader, key, 0);
    int v;
    if (r) v = atoi(r);
    else v = 0;
    if (own) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    ts_PushInt(a, b, v);
}
