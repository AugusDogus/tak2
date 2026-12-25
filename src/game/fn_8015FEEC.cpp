// ppcdiff-plain: off the original copies uninitialised record words (Rec.w of grapnel records, Rec.dir of swing markers without a Dir partner); with the frame zeroed (PPC_ZEROSTACK) both sides copy the same stale words
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/alloc.h"
struct Dummy { Vec3f pos; char name[0x20]; };
struct Level;
extern "C" {
extern char lbl_803D53E4[];
int fn_801CC30C(char*, int);             // number of dummies
Dummy* fn_801CC2A8(char*, int, int);     // dummy by index
int fn_80190EDC(const char*, const char*, unsigned);   // strncmp
int fn_80190C20(const char*, const char*);        // strcmp
}
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};
// Marker record: position, direction, kind (0 swing, 1 swing with direction marker, 2 grapnel) and squared distance to the ground marker.
struct Marker { Vec3f pos; Vec3f dir; S32 kind; F32 ground; };
struct Tongue { char pad[0x170]; Array<Marker> marks; };
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

// Collect the frog-tongue markers of the level object list into the array at +0x170: a record per
// "FrogTongueGrapnel", and per "FrogTongueSwing..." marker (that is neither of the exact
// Dir/Gnd names) a record with the direction to its same-keyed "...SwingDir" partner (normalised)
// and the squared distance to its "...SwingGnd" partner.
extern "C" void fn_8015FEEC(Tongue* s)
{
    int n = fn_801CC30C(lbl_803D53E4, 0);
    for (int i = 0; i < n; i++) {
        Dummy* d = fn_801CC2A8(lbl_803D53E4, i, 0);
        if (fn_80190EDC(d->name, "FrogTongueGrapnel", 17) == 0) {
            Marker r;
            r.pos = d->pos;
            r.kind = 2;
            Zero(r.dir);
            s->marks.Add(r);
        } else if (fn_80190EDC(d->name, "FrogTongueSwing", 15) == 0 && fn_80190EDC(d->name, "FrogTongueSwingDir", 18) != 0
                   && fn_80190EDC(d->name, "FrogTongueSwingGnd", 18) != 0) {
            Marker r;
            r.pos = d->pos;
            r.kind = 0;
            r.ground = 3.39e38f;
            for (int j = 0; j < n; j++) {
                Dummy* e = fn_801CC2A8(lbl_803D53E4, j, 0);
                if (fn_80190EDC(e->name, "FrogTongueSwingDir", 18) == 0 && fn_80190C20(d->name + 15, e->name + 18) == 0) {
                    r.kind = 1;
                    Vec3f v = d->pos - e->pos;
                    r.dir = v;
                    float l = r.dir.Length();
                    r.dir *= 1.0f / l;
                    break;
                }
            }
            Array<Marker>* a = &s->marks;
            for (int j = 0; j < n; j++) {
                Dummy* e = fn_801CC2A8(lbl_803D53E4, j, 0);
                if (fn_80190EDC(e->name, "FrogTongueSwingGnd", 18) == 0 && fn_80190C20(d->name + 15, e->name + 18) == 0) {
                    Vec3f v = d->pos - e->pos;
                    r.ground = LenSq(v);
                    break;
                }
            }
            a->Add(r);
        }
    }
}
