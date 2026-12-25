#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x92300000 PPC_POKE=0x92000018=100,0x92000014=0x92200000,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x92300000 PPC_POKE=0x92000018=10,0x92000014=0x92200000,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x0 PPC_POKE=0x92000018=10,0x92000014=0x0,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=22,fn_801BB95C=0x92300000 PPC_POKE=0x92000018=10,0x92000014=0x0,0x92100000=0x61620963,0x92100004=0x2f643b65,0x92100008=0x5c0d0a20,0x9210000c=0x20660d67,0x92100010=0x0a3b685c,0x92100014=0x780a0000,0x92100018=0x00000000,0x9210001c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_80190E70=0 PPC_POKE=0x92000018=100,0x92000014=0x92200000,0x92100000=0
// ppcdiff-run: PPC_ARGS=a2=0
extern "C" {
int fn_80190E70(const S8*);              // strlen
const S8* fn_801C43C8(const S8*);        // skip blanks; returns a1..a1
void fn_801C43FC(S8*);                   // trim the end
}
struct Mgr {
    char p0[0x14];
    GP(S8) line;                         // +0x14: command buffer
    S32 size;                            // +0x18
};
extern "C" void fn_801C354C(Mgr*, S8*);  // run one command
// Run a command text: commands end at a newline or ';', blanks are skipped, tabs become spaces
// and '/' becomes '\\'; a '\\' continues the command on the next line. Uses o's line buffer.
extern "C" int fn_801C1F48(Mgr* o, const S8* text)
{
    int len = fn_80190E70(text) + 1;
    if (len > o->size) {
        if (o->line) delete[] o->line;
        o->line = 0;
    }
    if (!o->line) {
        o->size = len;
        o->line = new S8[len];
        if (!o->line) return 0;
    }
    while (*text) {
        S8* d = o->line;
        text = fn_801C43C8(text);
        while (*text != 0 && *text != '\n' && *text != ';') {
            if (*text != '\r' && *text != '\\') {
                if (*text == '\t') *d++ = ' ';
                else if (*text == '/') *d++ = '\\';
                else *d++ = *text;
            }
            if (*text != '\\') text++;
            else {
                text = fn_801C43C8(text + 1);
                while (*text == '\r' || *text == '\n') text++;
            }
        }
        *d = 0;
        fn_801C43FC(d);
        if (*o->line) fn_801C354C(o, o->line);
        if (*text == '\n' || *text == ';') text++;
    }
    return 1;
}
