// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=0 PPC_VRET=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=0 PPC_VRET=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0 PPC_VRET=1 PPC_SEEDSTUB=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000,a1+0x3c=0x84000000,0x84000008=0,0x84000074=0,0x840000e0=0,0x8400014c=0
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=1 PPC_VRET=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000,a1+0x3c=0x84000000,0x84000008=0,0x84000074=0,0x840000e0=0,0x8400014c=0
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=1 PPC_VRET=1 PPC_SEEDSTUB=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=1 PPC_VRET=0 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
struct An { char pad[0x34]; VS1(a) virtual int Q1(); virtual int Q2(int n); virtual int Q3(int i, char* rec); virtual int Q4(void* a, void* b); };
extern "C" {
extern S32 lbl_80407054, lbl_80407058;
extern char lbl_80380230[], lbl_80380238[], lbl_80380240[], lbl_803802A4[], lbl_80380248[], lbl_803802AC[], lbl_803802DC[];
extern char lbl_8038030C[], lbl_80380314[], lbl_8038031C[], lbl_8038034C[], lbl_80380274[], lbl_80380378[];
int fn_8023E828(void*, char*);
int fn_80190E70(const char*);
int fn_80190EDC(const char*, const char*, int);
int fn_8018E650(char*, const char*, ...);
int fn_802AF10C(void*, void*, char*);
}
extern "C" int fn_8023A238(char* o, char* a, char* name)
{
    char buf[0x18];
    char buf2[0x100];
    PORT_TEMP0(GP(char), rec);   // out-parameter of fn_802AF10C (a guest pointer)
    if (fn_8023E828(o, name)) {
        char* r27 = F(GP(char), a, 0xc);
        int n = 1;
        rec = F(GP(char), r27, 0x10);
        int len = fn_80190E70(name);
        for (int i = 0; i < F(U16, r27, 0); i++) {
            if (fn_80190EDC(F(GP(char), rec, 0xd8) + 0xb0, name, len) == 0 && F(U8, F(GP(char), rec, 0xd8) + 0xb0, len) == 0x21)
                n++;
            rec += 0xe0;
        }
        if (((An*)o)->Q2(n)) {
            int r26 = lbl_80407058;
            int r24 = lbl_80407054;
            int r23 = r24 | r26;
            int off = 0x6c;
            for (int i = 1; i < n; i++, off += 0x6c) {
                fn_8018E650(buf, lbl_80380230, (char*)F(GP(char), o, 4), i);
                fn_802AF10C(r27, &rec, buf);
                if (!((An*)o)->Q3(i, rec))
                    goto fail;
                fn_8018E650(buf, lbl_80380238, (char*)F(GP(char), o, 4), i);
                if (fn_802AF10C(r27, F(GP(char), o, 0x3c) + off + 8, buf))
                    F(S32, F(GP(char), o, 0x3c) + off, 4) = r26;
                fn_8018E650(buf, lbl_80380240, (char*)F(GP(char), o, 4), i);
                if (fn_802AF10C(r27, &rec, buf)) {
                    char* E = F(GP(char), o, 0x3c) + off;
                    if (F(S32, E, 8) != 0) {
                        fn_8018E650(buf2, lbl_80380248, (char*)F(GP(char), o, 4), i);
                        fn_8018E650(buf2, lbl_80380274, (char*)F(GP(char), o, 4), i, (char*)F(GP(char), o, 4), i);
                        goto fail;
                    }
                    F(GP(char), E, 8) = rec;
                    F(S32, F(GP(char), o, 0x3c) + off, 4) = r24;
                }
                fn_8018E650(buf, lbl_803802A4, (char*)F(GP(char), o, 4), i);
                if (fn_802AF10C(r27, &rec, buf)) {
                    char* E = F(GP(char), o, 0x3c) + off;
                    if (F(S32, E, 8) != 0) {
                        fn_8018E650(buf2, lbl_80380248, (char*)F(GP(char), o, 4), i);
                        if (F(S32, F(GP(char), o, 0x3c) + off, 4) == r26)
                            fn_8018E650(buf2, lbl_803802AC, (char*)F(GP(char), o, 4), i, (char*)F(GP(char), o, 4), i);
                        else
                            fn_8018E650(buf2, lbl_803802DC, (char*)F(GP(char), o, 4), i, (char*)F(GP(char), o, 4), i);
                        goto fail;
                    }
                    F(GP(char), E, 8) = rec;
                    F(S32, F(GP(char), o, 0x3c) + off, 4) = r23;
                }
            }
            fn_8018E650(buf, lbl_8038030C, (char*)F(GP(char), o, 4));
            if (fn_802AF10C(r27, F(GP(char), o, 0x3c) + 8, buf))
                F(S32, F(GP(char), o, 0x3c), 4) = lbl_80407054;
            fn_8018E650(buf, lbl_80380314, (char*)F(GP(char), o, 4));
            if (fn_802AF10C(r27, &rec, buf)) {
                char* E0 = F(GP(char), o, 0x3c);
                if (F(S32, E0, 8) != 0) {
                    fn_8018E650(buf2, lbl_8038031C, (char*)F(GP(char), o, 4));
                    fn_8018E650(buf2, lbl_8038034C, (char*)F(GP(char), o, 4), (char*)F(GP(char), o, 4));
                    goto fail;
                }
                F(GP(char), E0, 8) = rec;
                F(S32, F(GP(char), o, 0x3c), 4) = lbl_80407054 | lbl_80407058;
            }
            char* oc = F(GP(char), o, 0xc);
            int b0 = F(U8, F(GP(char), F(GP(char), oc, 0x34), 0xd8), 0xc8);
            char* q = oc + 0x68;
            for (int i = 2; i < n; i++, q += 0x34) {
                int b = F(U8, F(GP(char), F(GP(char), q, 0), 0xd8), 0xc8);
                if (b != b0) {
                    fn_8018E650(buf2, lbl_80380378, (char*)F(GP(char), o, 4), i, b, b0);   // "Chain bone %s!%d is in group %d but is expected to be in group %d."
                    goto fail;
                }
            }
            if (((An*)o)->Q4(a, a + 0x10)) {
                F(S32, o, 0x188) = 0;
                return 1;
            }
        }
    }
fail:
    return ((An*)o)->Q1();
}
