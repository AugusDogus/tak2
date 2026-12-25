#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D5C[], lbl_803C5D1C[];
char* fn_801D5FBC(void*, void*, int);  // script object argument
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_80207CA4(int, void*, int, int, int, int, int, int);
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct Info { U32 kind; };
struct Rec { GP(Info) info; };

// Script (object, id): classify the object: 1/3/5 by the kind of record id for type
// lbl_803C5D5C (4 for kind 0x3e), 4 for a kind-0x29 lbl_803C5D1C, else 0.
extern "C" void fn_80010924(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int id = fn_802AB650(a, b);
    int r = 0;
    if (IsType(o, lbl_803C5D5C)) {
        Rec* rec;
        fn_80207CA4(id, &rec, 0, 0, 0, 0, 0, 0);
        switch (rec->info->kind) {
        // The compiled test tree shows that more kinds than 0x27 and 0x2d..0x34 are listed here
        // and that the last run has a gap. Which ones is not recoverable: they equal the default.
        case 0x1e: case 0x1f:
        case 0x27:
        case 0x2d: case 0x2e: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34:
        case 0x62:
        default:
            r = 1;
            break;
        case 0x29:
        case 0x2c:
            r = 5;
            break;
        case 0x2a:
        case 0x2b:
            r = 3;
            break;
        case 0x3e:
            r = 4;
            break;
        }
    } else if (IsType(o, lbl_803C5D1C) && F(int, o, 0x1fc) == 0x29) {
        r = 4;
    }
    fn_802AB564(a, b, r);
}
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x1055,0x92710000=0x27 PPC_AFTER=fn_80207CA4:a2+0=0x92700000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x1055,0x92710000=0x29 PPC_AFTER=fn_80207CA4:a2+0=0x92700000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x1055,0x92710000=0x2a PPC_AFTER=fn_80207CA4:a2+0=0x92700000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x1055,0x92710000=0x3e PPC_AFTER=fn_80207CA4:a2+0=0x92700000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x1055,0x92710000=0x50 PPC_AFTER=fn_80207CA4:a2+0=0x92700000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x2055,0x926001fc=0x29,0x92600200=0x28
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x2055,0x926001fc=0x28,0x92600200=0x29
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x92700000=0x92710000,0x92600000=0x3055
