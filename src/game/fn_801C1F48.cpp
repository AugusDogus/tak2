#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x92300000 PPC_POKE=0x92000018=100,0x92000014=0x92200000,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x92300000 PPC_POKE=0x92000018=10,0x92000014=0x92200000,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x0 PPC_POKE=0x92000018=10,0x92000014=0x0,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x92300000 PPC_POKE=0x92000018=10,0x92000014=0x0,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=0 PPC_POKE=0x92000018=100,0x92000014=0x92200000,0x92100000=0
// ppcdiff-run: PPC_ARGS=a2=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80190E70(const char*);            // strlen
const char* fn_801C43C8(const char*);    // skip blanks; returns a1..a1
void fn_801C43FC(char*);                 // trim the end
void fn_801C354C(char*, char*);          // run one command
}
// Run a command text: commands end at a newline or ';', blanks are skipped, tabs become spaces
// and '/' becomes '\\'; a '\\' continues the command on the next line. Uses o's line buffer.
extern "C" int fn_801C1F48(char* o, const char* text)
{
    int len = fn_80190E70(text) + 1;
    if (len > F(int, o, 0x18)) {
        if (F(char*, o, 0x14)) delete[] F(char*, o, 0x14);
        F(char*, o, 0x14) = 0;
    }
    if (!F(char*, o, 0x14)) {
        F(int, o, 0x18) = len;
        F(char*, o, 0x14) = new char[len];
        if (!F(char*, o, 0x14)) return 0;
    }
    while (*text) {
        char* d = F(char*, o, 0x14);
        text = fn_801C43C8(text);
        signed char c = *text;
        if (c != 0 && c != '\n' && c != ';') {
            do {
                c = *text;
                if (c == '\r') goto next;
                if (c == '\\') goto cont;
                if (c == '\t') *d = ' ';
                else if (c == '/') *d = '\\';
                else *d = c;
                d++;
            next:
                if (*(unsigned char*)text == '\\') goto cont;
                text++;
                goto test;
            cont:
                text = fn_801C43C8(text + 1);
                c = *text;
                while (c == '\r' || c == '\n') c = *++text;
            test:
                c = *text;
            } while (c != 0 && c != '\n' && c != ';');
        }
        *d = 0;
        fn_801C43FC(d);
        if (*F(char*, o, 0x14)) fn_801C354C(o, F(char*, o, 0x14));
        c = *text;
        if (c == '\n' || c == ';') text++;
    }
    return 1;
}
