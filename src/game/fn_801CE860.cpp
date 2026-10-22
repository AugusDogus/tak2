#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern const char lbl_8037B25C[], lbl_8037B260[], lbl_8037B268[], lbl_8037B274[], lbl_8037B27C[], lbl_8037B28C[], lbl_8037B298[], lbl_8037B2A4[], lbl_8037B2AC[], lbl_8037B2B8[], lbl_8037B2BC[], lbl_8037B2C0[];
int fn_801B8BA0(int a);
int fn_801B8BE0();
void fn_801B8BD8(int v);
int fn_801BF5C4(int h, int a, int b);
void fn_801BFA14(int f, const char* s, int n);
void fn_801BF868(int f);
void fn_801BF510(int f, int flags);
int fn_80190E70(const char* s);   // strlen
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
extern "C" void fn_801CE860(Cfg* o, int a)
{
    const char* key;
    const char* val;
    int h = fn_801B8BA0(a);
    int g = fn_801B8BE0();
    fn_801B8BD8(0);
    o->file = fn_801BF5C4(h, 1, 1);
    fn_801B8BD8(g);
    if (o->file) {
        int i = 0;
        fn_801BFA14(o->file, lbl_8037B25C, 2);
        fn_801BFA14(o->file, lbl_8037B260, 5);
        fn_801BFA14(o->file, lbl_8037B268, 0xb);
        fn_801BFA14(o->file, lbl_8037B274, 4);
        fn_801BFA14(o->file, lbl_8037B27C, 0xc);
        fn_801BFA14(o->file, lbl_8037B28C, 8);
        fn_801BFA14(o->file, lbl_8037B298, 8);
        fn_801BFA14(o->file, lbl_8037B2A4, 6);
        fn_801BFA14(o->file, lbl_8037B2AC, 0xa);
        fn_801BFA14(o->file, lbl_8037B25C, 2);
        fn_801BFA14(o->file, lbl_8037B2B8, 1);
        for (; i < o->count; i++) {
            if (o->Item(i, &key, &val)) {
                fn_801BFA14(o->file, lbl_8037B2BC, 1);
                fn_801BFA14(o->file, key, fn_80190E70(key));
                fn_801BFA14(o->file, lbl_8037B2C0, 1);
                fn_801BFA14(o->file, val, fn_80190E70(val));
                fn_801BFA14(o->file, lbl_8037B2B8, 1);
                for (Lst* n = o->lst; n; n = n->next) n->Save(i);
            }
        }
        fn_801BF868(o->file);
        if (o->file) fn_801BF510(o->file, 3);
        o->file = 0;
    }
}
