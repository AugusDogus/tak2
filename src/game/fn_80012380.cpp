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
extern float lbl_80346638[];            // 0.0f
extern char lbl_80404DF8[];             // ""
}
static inline void Open(char* a, const char* section) {
    fn_801E1DF8(gAttrReader, F(int, F(char*, a, 0xc8), 0x1b4), 0);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, section);
}

// Script (section, key): settings value as a float (0 if missing).
extern "C" void Simple__GetFloatSelection(char* a, void* b) {
    float v = lbl_80346638[0];
    int own1, own2;
    char* section = ts_PopString(a, b, &own1);
    char* key = ts_PopString(a, b, &own2);
    Open(a, section);
    char* r = Attr_ReadString(gAttrReader, key, 0);
    if (r) sscanf(r, lbl_80346634, &v);
    if (own1 && section) delete[] section;
    if (own2 && key) delete[] key;
    ts_PushFloat(a, b, v);
}
