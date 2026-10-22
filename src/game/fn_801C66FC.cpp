extern "C" {
extern char lbl_8037AA98[];              // script blob path format
extern char lbl_8037AAAC[];              // load error message
extern char* lbl_804056A8;               // script blob cursor
int fn_8018E650(char*, const char*, ...);   // sprintf
char* fn_80273D64(const char*);          // load file
char* fn_80274F60(int, const char*, char*, int);
}
// Load the variable script blob for name and point the cursor at it.
extern "C" void fn_801C66FC(const char* name)
{
    char path[200];
    fn_8018E650(path, lbl_8037AA98, name, name);
    char* p = fn_80273D64(path);
    if (p) lbl_804056A8 = fn_80274F60(0x404, lbl_8037AAAC, p, 0);
    else lbl_804056A8 = p;
}
