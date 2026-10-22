#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct N { char name[0x80]; S32 i80; GP(N) prev; GP(N) next; };
struct L { char pad[4]; GP(N) head; GP(N) tail; S32 pad2; S32 count; };
extern "C" {
extern S32 lbl_80405760;
extern char lbl_80380070[];
extern char lbl_8038007C[];
void fn_80190DEC(char*, char*);
char* fn_8030C7F0(char*, int);
int fn_8018E650(char*, ...);
int fn_80238C4C(char*);
void* __builtin_new(unsigned);
}
extern "C" int fn_8023857C(L* l, char* s, int x) {
    char path[0x100];
    char tmp[0x100];
    if (lbl_80405760) {
        fn_80190DEC(tmp, s);
        char* p = fn_8030C7F0(tmp, 0x5c);
        if (!p) p = fn_8030C7F0(tmp, 0x2f);
        if (!p) {
            fn_8018E650(path, lbl_80380070, tmp, tmp);
        } else {
            *p = 0;
            p = p + 1;
            fn_8018E650(path, lbl_8038007C, tmp, p, p);
        }
    } else {
        fn_80190DEC(path, s);
    }
    if (!fn_80238C4C(path)) return 0;
    N* n = (N*)__builtin_new(0x8c);
    if (!n) return 0;
    fn_80190DEC(n->name, path);
    n->i80 = x;
    if (l->head == 0) {
        l->tail = n;
        l->head = n;
        n->prev = 0;
        n->next = 0;
    } else {
        n->next = 0;
        n->prev = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->count = l->count + 1;
    return 1;
}
