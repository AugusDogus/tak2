// ppcdiff-plain: off the original copies uninitialised record words (Rec.w of grapnel records, Rec.dir of swing markers without a Dir partner); with the frame zeroed (PPC_ZEROSTACK) both sides copy the same stale words
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" float lbl_80364CC0[];
#define VEC_ONE lbl_80364CC0[0]
#include "math/vec.h"
#include "game/array.h"
extern "C" {
extern char lbl_803D53E4[];
extern char lbl_80364C6C[];
extern char lbl_80364C80[];
extern char lbl_80364C90[];
extern char lbl_80364CA4[];
extern F32 lbl_80364CB8[];
extern F32 lbl_80364CBC[];
int fn_801CC30C(char*, int);
char* fn_801CC2A8(char*, int, int);
int fn_80190EDC(const char*, const char*, int);
int fn_80190C20(const char*, const char*);
}

// Marker record (32 bytes): position, direction, kind (0 swing, 1 swing with direction marker,
// 2 grapnel) and a distance/weight.
struct Rec {
    Vec3f pos;
    Vec3f dir;
    S32 kind;
    F32 w;
};

struct RArr {
    GP(Rec) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    void Add(const Rec& v) {
        int i = count;
        if (count == cap) {
            int oldSize = count * 32;
            int newSize = (count + grow) * 32;
            Rec* nd = (Rec*)new char[newSize];
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        Rec* d = data;
        Rec* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 32);
        d[i] = v;
        count++;
    }
};

// Collect the frog-tongue markers of the level object list into the array at +0x170: a record per
// "FrogTongueGrapnel", and per "FrogTongueSwing..." marker (that is neither of the exact
// Dir/Gnd names) a record with the direction to its same-keyed "...SwingDir" partner (normalised)
// and the squared distance to its "...SwingGnd" partner.
extern "C" void fn_8015FEEC(char* p) {
    int n = fn_801CC30C(lbl_803D53E4, 0);
    for (int i = 0; i < n;) {
        char* node = fn_801CC2A8(lbl_803D53E4, i, 0);
        char* name = node + 0xc;
        int next = i + 1;
        if (fn_80190EDC(name, lbl_80364C6C, 0x11) == 0) {
            Rec r;
            r.pos = F(Vec3f, node, 0);
            r.kind = 2;
            float k = lbl_80364CB8[0];
            r.dir.x = k; r.dir.y = k; r.dir.z = k;
            ((RArr*)(p + 0x170))->Add(r);
        } else {
            int t = fn_80190EDC(name, lbl_80364C80, 0xf);
            if (t != 0) { i = next; continue; }
            if (fn_80190EDC(name, lbl_80364C90, 0x12) == 0) { i = next; continue; }
            if (fn_80190EDC(name, lbl_80364CA4, 0x12) == 0) { i = next; continue; }
            Rec r;
            r.pos = F(Vec3f, node, 0);
            r.kind = t;
            r.w = lbl_80364CBC[0];
            for (int j = 0; j < n; j++) {
                char* m = fn_801CC2A8(lbl_803D53E4, j, 0);
                if (fn_80190EDC(m + 0xc, lbl_80364C90, 0x12) == 0 && fn_80190C20(node + 0x1b, m + 0x1e) == 0) {
                    r.kind = 1;
                    r.dir = F(Vec3f, node, 0) - F(Vec3f, m, 0);
                    r.dir *= VEC_ONE / r.dir.Length();
                    break;
                }
            }
            for (int j = 0; j < n; j++) {
                char* m = fn_801CC2A8(lbl_803D53E4, j, 0);
                if (fn_80190EDC(m + 0xc, lbl_80364CA4, 0x12) == 0 && fn_80190C20(node + 0x1b, m + 0x1e) == 0) {
                    Vec3f d = F(Vec3f, node, 0) - F(Vec3f, m, 0);
                    r.w = (d * d).Ref().Sum();
                    break;
                }
            }
            ((RArr*)(p + 0x170))->Add(r);
        }
        i = next;
    }
}
