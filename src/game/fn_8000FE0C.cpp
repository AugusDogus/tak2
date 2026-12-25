#include "port/types.h"
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x1002c/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x10056/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x10065/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x10077/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100a7/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100a8/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100a9/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100aa/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100ab/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100b7/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100d5/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100da/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x100fd/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x10102/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x10146/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x10147/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x1015a/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20007/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20008/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20009/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2000b/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2000c/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2000d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2000e/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20011/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20025/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20026/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2002e/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20031/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20032/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20033/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2003b/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2003f/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20040/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20041/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20043/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20044/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20045/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20046/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2004b/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2004c/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2004d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2004e/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20051/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20059/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20067/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2006a/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2006b/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2006d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2006e/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2006f/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2007a/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20083/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2009f/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200a0/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200ae/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200af/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200b0/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200b1/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200c4/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200c5/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200d8/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200e7/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200ea/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200ed/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x200fa/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2011d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20121/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20122/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x2012c/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x20156/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x30074/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x3008d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x300c0/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x300c1/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x300c2/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x300cf/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x300d9/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8002f/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8003c/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80063/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80064/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8009c/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x800e5/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x800f6/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8010d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8010e/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80113/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80114/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80117/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8011e/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8011f/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80120/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x80125/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8014b/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x8015d/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0xa0070/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0xa00e6/3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x12345 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D5340[];           // message dispatcher
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);  // script object argument
void fn_801CA81C(void*, int, void*, void*, void*);
}

// Script: send message arg0 from the caller; the message id decides which further script
// arguments are read (an int, a float, a pointer and/or a target object).
extern "C" void fn_8000FE0C(char* a, void* b) {
    int msg = fn_802AB650(a, b);
    void* data = 0;
    char* target = 0;
    float f;
    int i;
    switch (msg) {
    // No arguments. The shape of the original compare tree needs more labels than its compares show, so
    // the values under "inferred" are guesses: only their number in each gap is known. They do nothing,
    // like every id that is not listed. The empty test is inferred too (the original had something here
    // that left no code).
    case 0x1002c:
    case 0x10056:
    case 0x10077:
    case 0x100b7:
    case 0x100fd:
    case 0x10102:
    case 0x10146:
    case 0x10147:
    case 0x1015a:
    case 0x20033:
    case 0x2003b:
    case 0x20043:
    case 0x20044:
    case 0x2009f:
    case 0x200a0:
    case 0x2012c:
    case 0x8009c:
    case 0x800e5:
    case 0x800f6:
    case 0x8010d:
    case 0x80113:
    case 0x80114:
    case 0x80117:
    case 0x8011f:
    case 0x80120:
    case 0x8014b:
    case 0x8015d:
    case 0xa0070:
    // inferred
    case 0x10020:
    case 0x10023:
    case 0x10081:
    case 0x10090:
    case 0x100ad:
    case 0x1012a:
    case 0x1012b:
    case 0x10150:
    case 0x10159:
    case 0x1015c:
    case 0x1015e:
    case 0x20086:
    case 0x80080:
    case 0x8009b:
    case 0x800a4:
    case 0x800a6:
    case 0x800eb:
    case 0x800ec:
    case 0x800f8:
    case 0x80135:
    case 0x80155:
    case 0x80157:
    case 0x90068:
        if (data) {}
        break;
    // float argument
    case 0x2000b:
    case 0x200ae:
    case 0x200af:
    case 0x200c4:
    case 0x300d9:
        f = fn_802AB6B8(a, b);
        data = &f;
        target = fn_801D5FBC(a, b, 0);
        break;
    // target (flag 1)
    case 0xa00e6:
        target = fn_801D5FBC(a, b, 1);
        break;
    // target + int argument
    case 0x100ab:
    case 0x20011:
    case 0x20031:
    case 0x20032:
    case 0x200d8:
    case 0x200ea:
        target = fn_801D5FBC(a, b, 0);
        i = fn_802AB650(a, b);
        data = &i;
        break;
    // int argument
    case 0x10065:
    case 0x2004e:
    case 0x20051:
    case 0x8002f:
    case 0x8003c:
    case 0x80063:
    case 0x80064:
    case 0x80125:
        i = fn_802AB650(a, b);
        data = &i;
        break;
    // the caller
    case 0x20059:
        target = F(char*, a, 0xc8);
        break;
    // float argument
    case 0x2006a:
    case 0x2006b:
        f = fn_802AB6B8(a, b);
        data = &f;
        target = fn_801D5FBC(a, b, 0);
        break;
    // pointer argument
    case 0x2006d:
    case 0x2007a:
    case 0x8010e:
    case 0x8011e:
        data = PORT_PTR(void, fn_802AB650(a, b));
        break;
    // target
    case 0x100a7:
    case 0x100a8:
    case 0x100a9:
    case 0x100aa:
    case 0x100d5:
    case 0x100da:
    case 0x20007:
    case 0x20008:
    case 0x20009:
    case 0x2000c:
    case 0x2000d:
    case 0x2000e:
    case 0x20025:
    case 0x20026:
    case 0x2002e:
    case 0x2003f:
    case 0x20040:
    case 0x20041:
    case 0x20045:
    case 0x20046:
    case 0x2004b:
    case 0x2004c:
    case 0x2004d:
    case 0x20067:
    case 0x2006e:
    case 0x2006f:
    case 0x20083:
    case 0x200b0:
    case 0x200b1:
    case 0x200c5:
    case 0x200e7:
    case 0x200ed:
    case 0x200fa:
    case 0x2011d:
    case 0x20121:
    case 0x20122:
    case 0x20156:
    case 0x300c0:
    case 0x300c1:
    case 0x300c2:
    case 0x300cf:
        target = fn_801D5FBC(a, b, 0);
        break;
    // pointer argument + target
    case 0x30074:
    case 0x3008d:
        data = PORT_PTR(void, fn_802AB650(a, b));
        target = fn_801D5FBC(a, b, 0);
        break;
    }
    fn_801CA81C(lbl_803D5340, msg, data, F(char*, a, 0xc8), target);
}
