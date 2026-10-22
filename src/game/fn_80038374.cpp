#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034BB90[];             // ""
extern char lbl_8034BB94[];             // " \""
extern char lbl_8034BB98[];             // "\""
int fn_8003A6E0(char*, int);            // read next token
const char* fn_8003A928(char*, int);    // name of a token kind
char* fn_80190CB4(char*, const char*);  // strcat
}

// Read the next token and check it is one of kinds a, b, c (-1: any). On a mismatch the list
// of expected kinds is formatted (for a message that is compiled out) and 0 is returned.
extern "C" int fn_80038374(char* p, int a, int b, int c) {
    if (!fn_8003A6E0(p, 0)) return 0;
    int k = F(int, p, 0x198);
    if (k == a || k == b || k == c) return 1;
    if (a == -1) return 1;
    const char* na = fn_8003A928(p, a);
    const char* nb = fn_8003A928(p, b);
    const char* nc = fn_8003A928(p, c);
    char buf[100];
    buf[0] = lbl_8034BB90[0];
    if (na) {
        fn_80190CB4(buf, lbl_8034BB94);
        fn_80190CB4(buf, na);
        fn_80190CB4(buf, lbl_8034BB98);
    }
    if (nb) {
        fn_80190CB4(buf, lbl_8034BB94);
        fn_80190CB4(buf, nb);
        fn_80190CB4(buf, lbl_8034BB98);
    }
    if (nc) {
        fn_80190CB4(buf, lbl_8034BB94);
        fn_80190CB4(buf, nc);
        fn_80190CB4(buf, lbl_8034BB98);
    }
    return 0;
}
