// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x2030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x2030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xff030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xff030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x2ff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x2ff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xffff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xffff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x203ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x203ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xff03ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xff03ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x2ffff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x2ffff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xffffff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xffffff00
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_80301A34(char* t, int kind, int b, char* q, char* a, int i, int a1);
void fn_80300F5C(char* t, int tag, char* p1, char* p2);
}
// Tables of the clip record a: four byte tables at a+0xb (B), +0xc (C), +0xd (D), +0xe (E), 4 bytes per edge i, entry 0xff = unused;
// the entries index the 0xc0-byte vertex records at t[0x15c].
static inline void Emit(char* t, int tag, const char* a, int tab, int i) {
    int e = F(unsigned char, a, tab + i * 4);
    char* r = F(char*, t, 0x15c) + e * 0xc0;
    int o1, o2;
    if (tab == 0xb) { o1 = 0xc; o2 = 0x6c; }
    else if (tab == 0xc) { o1 = 0; o2 = 0x60; }
    else if (tab == 0xd) { o1 = 0x24; o2 = 0x84; }
    else { o1 = 0x18; o2 = 0x78; }
    fn_80300F5C(t, tag, r + o1, r + o2);
}
static inline int Kind(int tab) { return tab == 0xb ? 0 : tab == 0xc ? 2 : tab == 0xd ? 1 : 3; }
static inline bool Has(const char* a, int tab, int i) { return F(unsigned char, a, tab + i * 4) != 0xff; }

// Clip step for polygon edge i of the record a: by the mode a[0x1b+i] (0..4) the combination of up to four neighbour vertex records
// (tables B/C/D/E) that are present is emitted behind b (tags b+5..b+8) after the edge classification fn_80301A34; the mode written
// to *ctrl (0,1,3|2,4,5) and the number of emitted points (5..9) are returned.
extern "C" int fn_80301CB0(char* t, char* q, char* a, int i, int b, char* ctrl) {
    int m = F(unsigned char, a, 0x1b + i);
    int n = 5;
    if (m == 0) {
        fn_80301A34(t, 0, b, q, a, i, F(unsigned char, a, 1));
        *ctrl = m;
    } else if (m == 1) {
        *ctrl = m;
        int first;
        if (Has(a, 0xd, i)) first = 0xd;
        else if (Has(a, 0xe, i)) first = 0xe;
        else if (Has(a, 0xc, i)) first = 0xc;
        else first = 0xb;
        n = 6;
        fn_80301A34(t, Kind(first), b, q, a, i, F(unsigned char, a, 1));
        Emit(t, b + 5, a, first, i);
    } else if (m == 2) {
        *ctrl = 3;
        int p, r;
        if (Has(a, 0xd, i)) {
            if (Has(a, 0xe, i)) { *ctrl = m; p = 0xd; r = 0xe; }
            else if (Has(a, 0xb, i)) { p = 0xb; r = 0xd; }
            else { p = 0xd; r = 0xc; }
        } else {
            if (Has(a, 0xb, i)) {
                if (Has(a, 0xc, i)) { *ctrl = m; p = 0xb; r = 0xc; }
                else { p = 0xe; r = 0xb; }
            } else { p = 0xc; r = 0xe; }
        }
        n = 7;
        fn_80301A34(t, Kind(p), b, q, a, i, F(unsigned char, a, 1));
        Emit(t, b + 5, a, p, i);
        Emit(t, b + 6, a, r, i);
    } else if (m == 3) {
        int p, r, s;
        if (!Has(a, 0xd, i)) { p = 0xe; r = 0xb; s = 0xc; }
        else if (!Has(a, 0xe, i)) { p = 0xd; r = 0xc; s = 0xb; }
        else if (!Has(a, 0xc, i)) { p = 0xb; r = 0xd; s = 0xe; }
        else { p = 0xc; r = 0xe; s = 0xd; }
        n = 8;
        fn_80301A34(t, Kind(p), b, q, a, i, F(unsigned char, a, 1));
        Emit(t, b + 5, a, p, i);
        Emit(t, b + 6, a, r, i);
        Emit(t, b + 7, a, s, i);
        *ctrl = 4;
    } else if (m == 4) {
        fn_80301A34(t, 0, b, q, a, i, F(unsigned char, a, 1));
        n = 9;
        Emit(t, b + 5, a, 0xb, i);
        Emit(t, b + 6, a, 0xd, i);
        Emit(t, b + 7, a, 0xc, i);
        Emit(t, b + 8, a, 0xe, i);
        *ctrl = 5;
    }
    return n;
}
