extern "C" {
extern char lbl_8037AA98[];              // script blob path format
extern char lbl_8037AAAC[];              // load error message
extern char* lbl_804056A8;               // script blob cursor
int sprintf(char*, const char*, ...);   // sprintf
char* dblFind(const char*);          // load file
char* dblFindSection(int, const char*, char*, int);
}
// Load the variable script blob for name and point the cursor at it.
extern "C" void VariableContext__LoadWorldDbv(const char* name)
{
    char path[200];
    sprintf(path, lbl_8037AA98, name, name);
    char* p = dblFind(path);
    if (p) lbl_804056A8 = dblFindSection(0x404, lbl_8037AAAC, p, 0);
    else lbl_804056A8 = p;
}
