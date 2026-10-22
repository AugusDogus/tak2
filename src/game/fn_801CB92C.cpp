// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=0,fn_801CB364=0x92500000
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=0,fn_801CB364=0x92500000
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=1,fn_801CB364=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=1,fn_801CB364=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=5
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=5
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=0
#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" {
extern GP(char) lbl_803D53E4[];
extern char lbl_8037B0BC[];
extern char lbl_8037B0C4[];
extern char lbl_8037B0D0[];
extern char lbl_8037B0D8[];
extern S32 lbl_804056A0;
int fn_80190C20(const char*, const char*);
void fn_80190DEC(char*, const char*);
void fn_80190CB4(char*, const char*);
int fn_801C0398(char*);
int fn_80273A0C(int);
int fn_80273D64(char*);
int fn_801CB364(void*, char*, int, int);
void fn_801C035C(int, char*);
void fn_801C1B80(int, const char*, ...);
}
extern "C" int fn_801CB92C(int self, const char* a, const char* b, int c)
{
    if (!fn_80190C20(a, lbl_8037B0BC)) return 0;
    PORT_TEMP0(char, buf[0x100]);   // handed to guest string code (guest stack on the host)
    char* p = buf;
    fn_80190DEC(p, (const char*)lbl_803D53E4[0]);
    if (b) fn_80190CB4(p, b);
    else fn_80190CB4(p, lbl_8037B0C4);
    fn_80190CB4(buf, a);
    fn_80190CB4(buf, lbl_8037B0D0);
    int r = fn_801C0398(buf);
    if (r) return r;
    if (fn_80273A0C(0x20) && !fn_80273D64(buf)) return 0;
    r = fn_801CB364(lbl_803D53E4, buf, 0, c);
    if (r) {
        fn_801C035C(r, buf);
        fn_801C1B80(lbl_804056A0, lbl_8037B0D8, a, buf);
    }
    return r;
}
