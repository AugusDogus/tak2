#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// vsret=3 vsout=2 vargs=1
// ppcdiff: vfill=3 vargs=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern float lbl_8035B230[], lbl_8035B234[];
extern char lbl_803D613C[], lbl_803736A8[], lbl_80344EA0[];
float fn_8026CE3C(char*, int);
int fn_8022961C(char*);
void fn_800AB214(char*, char*, char*, int);
extern GP(char) lbl_80404F64;
}

struct Globals {
    char pad[0x3a0];
    GP(char) game;
    char pad2[0x38];
    GP(char) players[2];
    U32 count;
    char* Get(unsigned i) { return i < count ? players[i] : 0; }
};
struct Trk { S32 a; VS1(t) virtual void Get(S32* out); };            // vptr +4, entry 1
struct SubB { VS8(a) VS6(b) virtual char* Obj(); };                  // entry 14
struct PathV { char pad[0x14]; VS1(p) virtual Vec3f Eval(float s); }; // vptr +0x14, entry 1

// Trigger zone update: for each player (t+0x538 flags 0x2000: near the path polyline, 0x1000: inside the
// oriented box of the sub-object, else: shape query) keeps the list of players inside (t+0x540, 16 entries).
extern "C" void fn_800AA50C(char* t, int notify, int stop) {
    if (F(int, t, 0x520) == 0) return;
    float k = lbl_8035B230[0];
    for (int i = 0; i < F(int, ((Globals*)lbl_80404F64)->game, 0x10); i++) {
        char* p = ((Globals*)lbl_80404F64)->Get(i);
        if (!p) break;
        int hit = 0;
        unsigned fl = F(unsigned, t, 0x538);
        if (fl & 0x2000) {
            int out[2];
            ((Trk*)F(char*, p, 0x3cc))->Get(out);
            if (out[0] != 0) {
                Vec3f c = F(Vec3f, p, 0x34);
                char* path = F(char*, t, 0x51c);
                int n = F(int, path, 0x18);
                if (n > 0) {
                    float best = 0.0f;
                    int idx = 0;
                    for (int j = 0; j < n; j++) {
                        Vec3f d = F(Vec3f*, path, 0x1c)[j] - c;
                        float dd = d.x * d.x + d.z * d.z;
                        if (j == 0 || !(dd >= best)) { best = dd; idx = j; }
                    }
                    float s = fn_8026CE3C(F(char*, t, 0x51c), idx) + k;
                    path = F(char*, t, 0x51c);
                    Vec3f a = F(Vec3f*, path, 0x1c)[idx];
                    Vec3f b = ((PathV*)path)->Eval(s);
                    a.y = k; b.y = k; c.y = k;
                    Vec3f u = a - c;
                    Vec3f v = b - c;
                    float cy = v.x * u.z - u.x * v.z;
                    hit = cy <= lbl_8035B234[0];
                }
            }
        } else if (fl & 0x1000) {
            char* o = ((SubB*)(t + 0x190))->Obj();
            Vec3f* org = F(Vec3f*, o, 0x24);
            F32* m = F(F32*, o, 0x20);
            Vec3f pp = F(Vec3f, p, 0x34);
            float dx = pp.x - org->x, dy = pp.y - org->y, dz = pp.z - org->z;
            float x = dx * m[0] + dy * m[1] + dz * m[2];
            float y = dx * m[3] + dy * m[4] + dz * m[5];
            float z = dx * m[6] + dy * m[7] + dz * m[8];
            Vec3f* mn = (Vec3f*)(o + 4);
            Vec3f* mx = (Vec3f*)(o + 0x10);
            if (x < mn->x || x > mx->x || y < mn->y || y > mx->y || z < mn->z) hit = 0;
            else hit = z <= mx->z;
        } else {
            char* a = ((SubB*)(t + 0x190))->Obj();
            char* b = ((SubB*)(p + 0x190))->Obj();
            char q[0x28];
            F(int, q, 0) = 0;
            F(char*, q, 0x10) = lbl_803736A8;
            F(char*, q, 0x18) = a;
            F(char*, q, 0x1c) = b;
            F(int, q, 0x14) = 3;
            F(int, q, 0x20) = 0;
            hit = fn_8022961C(q);
            F(char*, q, 0x10) = lbl_80344EA0;
        }
        GP(char)* l = F(GP(char)*, t, 0x540);
        if (l) {
            if (!hit) {
                if (l[0] != 0) {
                    for (int j = 0; F(GP(char)*, t, 0x540)[j] != 0; j++) {
                        if (l[j] == p) {
                            int e = j;
                            do {
                                F(GP(char)*, t, 0x540)[e] = F(GP(char)*, t, 0x540)[e + 1];
                                e++;
                            } while (F(GP(char)*, t, 0x540)[e] != 0);
                            break;
                        }
                    }
                }
            } else {
                int j = 0;
                int found = 0;
                if (l[0] != 0) {
                    for (;;) {
                        if (l[j] == p) { found = 1; break; }
                        j++;
                        if (l[j] == 0) break;
                    }
                }
                if (found) hit = 0;
                else {
                    if (j <= 15) {
                        l[j] = p;
                        F(unsigned, p, 0x10c) |= 0x20000;
                    }
                    hit = 1;
                }
            }
        }
        if (hit) {
            if (notify) {
                fn_800AB214(t, p, lbl_803D613C, 0);
                F(int, t, 0x52c) = 1;
            }
            if (stop) {
                F(int, t, 0x530) = 1;
                return;
            }
        }
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x1000,0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x1000,0x92800024=0x92810000,0x92810000=0,0x92810004=0,0x92810008=0,0x92800020=0x92820000,0x92820000=0x3f800000,0x92820004=0,0x92820008=0,0x9282000c=0,0x92820010=0x3f800000,0x92820014=0,0x92820018=0,0x9282001c=0,0x92820020=0x3f800000,0x92800004=0,0x92800008=0,0x9280000c=0,0x92800010=0x40a00000,0x92800014=0x40a00000,0x92800018=0x40a00000 PPC_VRET=0x92800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0 PPC_VRET=0x92800000 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0,0x92700000=0x92601000,0x92700004=0x92600000,0x92700008=0 PPC_VRET=0x92800000 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a1=0x92500000,a2=1,a3=0 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0,0x92700000=0 PPC_VRET=0x92800000 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x2000,0x925003cc=0x92830000,0x926003cc=0x92830000,0x926013cc=0x92830000,0x9250051c=0x92840000,0x92840018=2,0x9284001c=0x92850000,0x92850000=0,0x92850004=0,0x92850008=0x40000000,0x9285000c=0x40400000,0x92850010=0,0x92850014=0 PPC_VRET=1 PPC_RETF=fn_8026CE3C=0.5 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x2000,0x9250051c=0x92840000,0x92840018=0 PPC_VRET=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=0
