#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=0,fn_80190D44=1 PPC_RET=fn_801CC020=0x92400000,fn_801CBA50=0 PPC_RETFSEQ=fn_801E1E30=1.5/2.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=0,fn_80190D44=0 PPC_RET=fn_801CC020=0,fn_801CBA50=0 PPC_RETFSEQ=fn_801E1E30=1.5/2.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=0,fn_80190D44=1 PPC_RET=fn_801CC020=0,fn_801CBA50=0 PPC_RETFSEQ=fn_801E1E30=1.5/2.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=1/0,fn_80190D44=1 PPC_RET=fn_801CC020=0,fn_801CBA50=0x92400000 PPC_RETFSEQ=fn_801E1E30=1.5/2.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=1/0,fn_80190D44=1 PPC_RET=fn_801CC020=0,fn_801CBA50=0 PPC_RETFSEQ=fn_801E1E30=1.5/2.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=1/1,fn_80190D44=1 PPC_RET=fn_801CC020=0,fn_801CBA50=0 PPC_RETFSEQ=fn_801E1E30=1.5/2.5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000,0x92200000=0x42000000,0x92400040=0x3f800000,0x92400044=0x40000000,0x92400048=0x40400000 PPC_RETSEQ=fn_801E1E58=0x92100000/0x92200000,fn_80190C20=0,fn_80190D44=1 PPC_RET=fn_801CC020=0x92400000,fn_801CBA50=0 PPC_RETFSEQ=fn_801E1E30=0/0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_801E1E58=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0 PPC_RET=fn_801E1E58=0x92100000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92100000=0x41000000 PPC_RETSEQ=fn_801E1E58=0x92100000/0
// ppcdiff-run: PPC_SEEDSTUB=1
struct V3 { F32 x, y, z; };
struct O { char pad[0x25c]; S32 f25c; char pad2[0x380 - 0x260]; V3 p; F32 f38c, f390; };
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
extern char lbl_8037DAE4[];
extern char lbl_8037DAF0[];
extern char lbl_8037D1D8[];
extern char lbl_8037D1E0[];
extern char lbl_8037DAFC[];
extern char lbl_8037DB08[];
extern char lbl_8037DB14[];
extern const F32 lbl_8037DB28[];
extern const F32 lbl_8037DB2C[];
extern const F32 lbl_8037DB30[];
extern const F32 lbl_8037DB34[];
char* fn_801E1E58(char*, char*, char*);
float fn_801E1E30(char*, char*, char*);
int fn_80190C20(char*, char*);
int fn_80190D44(char*, char*);
V3* fn_801CC020(char*, char*, int);
char* fn_801CBA50(char*, char*, int, int);
}
extern "C" void fn_80204F30(O* o)
{
    o->f25c = 0;
    char* s1 = fn_801E1E58(lbl_803D55F4, lbl_8037DAE4, lbl_8037DAE4);
    if (s1 && *s1) {
        char* s2 = fn_801E1E58(lbl_803D55F4, lbl_8037DAF0, lbl_8037DAF0);
        if (s2 && *s2) {
            if (fn_80190C20(s1, lbl_8037D1D8) == 0) {
                V3* v = fn_801CC020(lbl_803D53E4, s2, 0);
                if (v) {
                    o->p = *v;
                    o->f25c = 1;
                } else if (fn_80190D44(s2, lbl_8037DAFC) == 0) {
                    o->p.x = lbl_8037DB28[0];
                    o->p.z = lbl_8037DB30[0];
                    o->p.y = lbl_8037DB2C[0];
                    o->f25c = 1;
                }
            } else if (fn_80190C20(s1, lbl_8037D1E0) == 0) {
                char* n = fn_801CBA50(lbl_803D53E4, s2, 0, 0);
                if (n) {
                    V3 t;
                    t.x = *(F32*)(n + 0x40);
                    t.y = *(F32*)(n + 0x44);
                    t.z = *(F32*)(n + 0x48);
                    o->p = t;
                    o->f25c = 1;
                }
            }
            o->f38c = fn_801E1E30(lbl_803D55F4, lbl_8037DB08, lbl_8037DB08);
            o->f390 = fn_801E1E30(lbl_803D55F4, lbl_8037DB14, lbl_8037DB14);
            if (o->f38c == lbl_8037DB34[0] && o->f390 == lbl_8037DB34[0])
                o->f25c = 0;
        }
    }
}
