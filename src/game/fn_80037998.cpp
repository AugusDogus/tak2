#include "port/types.h"
// ppcdiff-sweep: poke=a1+0x20c PPC_ARGS=a1=0x92500000,f1=100.0 PPC_RET=fn_8003A998=1,fn_80038370=0,fn_80038530=0,fn_80039688=0,fn_8003A0A0=0,fn_8003A3F8=0,fn_802F8988=0 PPC_POKE=a1+0x114=0
// ppcdiff-run: PPC_RET=fn_8003A998=0
// ppcdiff-run: PPC_RET=fn_8003A998=1,fn_8003A0A0=0
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8003A998(char*);
int fn_8003A0A0(char*);
int fn_8003A3F8(char*);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void fn_802F8988(float);
}

struct Ctl {
    S32 kind;
    F32 a, b;
    void SetLevel(float v) { b = v; }
};

// Command type 8 per-frame update: run the due script commands, then apply the volume (+0x84)
// to both particle controllers and set the rate (+0x88).
extern "C" int fn_80037998(char* p, float t) {
    while (F(float, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(int, p, 0x20c)) {
        case 13:
            if (!fn_8003A3F8(p)) return 0;
            break;
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    {
        Ctl* c = F(Ctl*, p, 0x40);
        float v = F(float, p, 0x84);
        c->b = v;
    }
    {
        float v = F(float, p, 0x84);
        Ctl* c = F(Ctl*, p, 0x44);
        c->b = v;
    }
    fn_802F8988(F(float, p, 0x88));
    return 1;
}
