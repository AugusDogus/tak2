#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern const char lbl_8037B25C[], lbl_8037B260[], lbl_8037B268[], lbl_8037B274[], lbl_8037B27C[], lbl_8037B28C[], lbl_8037B298[], lbl_8037B2A4[], lbl_8037B2AC[], lbl_8037B2B8[], lbl_8037B2BC[], lbl_8037B2C0[];
int fn_801B8BA0(int a);
int fn_801B8BE0();
void fn_801B8BD8(int v);
int File_Open(int h, int a, int b);
int File_Write(int f, const char* s, int n);
int File__Release(int f);
void File_Close(int f, int flags);
int strlen(const char* s);   // strlen
}
struct Lst {
    char pad[4]; GP(Lst) next;
    VS3(a) virtual void Save(int section);
};
struct Cfg {
    S32 count; GP(Lst) lst; S32 pad; S32 file; 
    VS5(a) virtual int Item(int i, const char** key, const char** val);   // slot 5
};
// Write the settings file for the argument a: a fixed header, then for every section its key / value line followed by the listeners' own lines; the file is closed at the end.
extern "C" int fn_801CE860(Cfg* o, int a)
{
    const char* key;
    const char* val;
    int h = fn_801B8BA0(a);
    int g = fn_801B8BE0();
    fn_801B8BD8(0);
    o->file = File_Open(h, 1, 1);
    fn_801B8BD8(g);
    if (o->file) {
        int i = 0;
        File_Write(o->file, lbl_8037B25C, 2);
        File_Write(o->file, lbl_8037B260, 5);
        File_Write(o->file, lbl_8037B268, 0xb);
        File_Write(o->file, lbl_8037B274, 4);
        File_Write(o->file, lbl_8037B27C, 0xc);
        File_Write(o->file, lbl_8037B28C, 8);
        File_Write(o->file, lbl_8037B298, 8);
        File_Write(o->file, lbl_8037B2A4, 6);
        File_Write(o->file, lbl_8037B2AC, 0xa);
        File_Write(o->file, lbl_8037B25C, 2);
        File_Write(o->file, lbl_8037B2B8, 1);
        for (; i < o->count; i++) {
            if (o->Item(i, &key, &val)) {
                File_Write(o->file, lbl_8037B2BC, 1);
                File_Write(o->file, key, strlen(key));
                File_Write(o->file, lbl_8037B2C0, 1);
                File_Write(o->file, val, strlen(val));
                File_Write(o->file, lbl_8037B2B8, 1);
                for (Lst* n = o->lst; n; n = n->next) n->Save(i);
            }
        }
        File__Release(o->file);
        if (o->file) File_Close(o->file, 3);
        o->file = 0;
    }
}
