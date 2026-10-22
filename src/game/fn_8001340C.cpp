#include "port/types.h"
extern "C" {
char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_80191044(char*, const char*, int);   // strncpy
int fn_80190E70(const char*);           // strlen
int fn_8026C034(void);
int fn_8026C3A4(int, const char*, int);
}
struct Named { S32 id; GP(char) name; };

// Script (entry): for an entry named "A<base><digits>", the entry named "B<base>" (digits
// stripped), if it exists; otherwise the entry itself.
extern "C" void fn_8001340C(char* a, void* b) {
    Named* e = (Named*)fn_802AB650(a, b);
    int r = 0;
    if (e->name[0] == 'A') {
        char buf[100];
        fn_80191044(buf, e->name, 99);
        buf[99] = 0;
        int n = fn_80190E70(buf) - 1;
        while ((unsigned char)(buf[n] - '0') <= 9) buf[n--] = 0;
        buf[0] = 'B';
        r = fn_8026C3A4(fn_8026C034(), buf, -1);
    }
    if (!r) r = (int)e;
    fn_802AB564(a, b, r);
}
