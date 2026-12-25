#include "port/types.h"
extern "C" {
int fn_801CEC8C(void* it, int);
int fn_801CEDE4(void* it, char* buf, int n);
void fn_801CEDB0(void* it);
void fn_801CECC4(void* it, int flags);
int CSurfaceTable_FindType(void* t, const char* name, int len);
int NameList__AddName(void* t, const char* s, int len);
void NameList__Clear(void* t);
}
struct StrTab { S32 count; char vp[4]; GP(char) items; };
struct Iter {
    S32 h;
    S32 pad;
    bool IsOpen() { return h != 0; }
};
// Build the string table from the lines of the file iterator: count them, allocate, then add each distinct line (clearing the table on failure).
extern "C" void fn_801CE17C(StrTab* t, int pa4)
{
    if (t->items == 0) {
        char buf[0x100];
        Iter it;
        int n = 0;
        fn_801CEC8C(&it, pa4);
        if (it.IsOpen()) {
            while (fn_801CEDE4(&it, buf, 0x100) > 0) n++;
        }
        if (n <= 0) { fn_801CECC4(&it, 2); return; }
        t->items = new char[n * 8];
        if (!t->items) { fn_801CECC4(&it, 2); return; }
        t->count = 0;
        if (it.IsOpen()) {
            fn_801CEDB0(&it);
            int len;
            while ((len = fn_801CEDE4(&it, buf, 0x100)) > 0) {
                if (CSurfaceTable_FindType(t, buf, -1) < 0) {
                    if (t->count >= n || !NameList__AddName(t, buf, len)) {
                        NameList__Clear(t);
                        fn_801CECC4(&it, 2);
                        return;
                    }
                }
            }
        }
        fn_801CECC4(&it, 2);
    }
}
