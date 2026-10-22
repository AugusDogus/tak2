extern "C" {
extern int lbl_803D6E74[];
extern char lbl_803831D4[];
extern char lbl_80383208[];
extern char lbl_803831DC[];
extern char* lbl_804056A0;               // log
char* fn_80273D64(const char*);          // find loaded set
char* fn_80274F60(int, const char*, char*, int);   // find entry
void fn_802B7EF0(char*);
void fn_802B827C(char*);
int fn_80275364(const char*);            // file exists
char* fn_801B8B68(const char*);
void fn_801C1A48(char*, const char*, ...);   // message
void fn_801C1B80(char*, const char*, ...);   // warning
void fn_801BCD70(int);                   // push heap
void fn_801BCE44(int);                   // pop heap
char* fn_80273FA0(const char*, int, int, int);   // load set
void fn_80275938(int, int);
}
// Texture set name: the loaded one (activating its entries) or load it; 0 when the file is missing.
extern "C" char* fn_80273AA0(const char* name, int a, int b)
{
    lbl_803D6E74[0] = 0;
    char* set = fn_80273D64(name);
    if (set) {
        char* t = fn_80274F60(0x82, lbl_803831D4, set, 0);
        if (t || (t = fn_80274F60(0x86, lbl_803831D4, set, 0)) != 0) fn_802B7EF0(t);
        t = fn_80274F60(0x67, lbl_803831D4, set, 0);
        if (t) fn_802B827C(t);
        return set;
    }
    if (!fn_80275364(name)) {
        fn_801C1B80(lbl_804056A0, lbl_803831DC, fn_801B8B68(name));
        fn_80275938(1, 0);
        return 0;
    }
    fn_801C1A48(lbl_804056A0, lbl_80383208, fn_801B8B68(name));
    fn_801BCD70(0x11);
    set = fn_80273FA0(name, 0, a, b);
    fn_801BCE44(0x11);
    return set;
}
