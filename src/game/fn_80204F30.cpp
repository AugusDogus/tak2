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
#include "math/vec.h"
struct Mtx44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Inst { char pad[0x10]; Mtx44 mtx; };
struct O {
    char pad[0x25c]; S32 f25c; char pad260[0x380 - 0x260]; Vec3f p; F32 f38c, f390;
};
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
char* fn_801E1E58(char*, const char*, const char*);   // config lookup (primary key, fallback key)
float fn_801E1E30(char*, const char*, const char*);   // the same for a float
int fn_80190C20(const char*, const char*);            // strcmp
int fn_80190D44(const char*, const char*);
Vec3f* fn_801CC020(char*, char*, int);
Inst* fn_801CBA50(char*, char*, int, int);
}
extern "C" void fn_80204F30(O* o)
{
    o->f25c = 0;
    char* type = fn_801E1E58(lbl_803D55F4, "target_type", "target_type");
    if (type && *type) {
        char* value = fn_801E1E58(lbl_803D55F4, "target_name", "target_name");
        if (value && *value) {
            if (fn_80190C20(type, "point") == 0) {
                Vec3f* v = fn_801CC020(lbl_803D53E4, value, 0);
                if (v) {
                    o->p = *v;
                    o->f25c = 1;
                } else if (fn_80190D44(value, "bearhack") == 0) {
                    o->p.Set(-3.0f, -1.0f, 11.0f);
                    o->f25c = 1;
                }
            } else if (fn_80190C20(type, "instance") == 0) {
                Inst* n = fn_801CBA50(lbl_803D53E4, value, 0, 0);
                if (n) {
                    o->p = n->mtx.Pos();
                    o->f25c = 1;
                }
            }
            o->f38c = fn_801E1E30(lbl_803D55F4, "target_yvel", "target_yvel");
            o->f390 = fn_801E1E30(lbl_803D55F4, "target_peak_height", "target_peak_height");
            if (o->f38c == 3.39e38f && o->f390 == 3.39e38f) o->f25c = 0;
        }
    }
}
