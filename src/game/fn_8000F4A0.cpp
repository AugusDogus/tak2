#include "port/types.h"
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0x92600000,fn_80293088=0x92700000 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600004=0x92610000,0x92600008=1,0x92610000=0x92620000,0x9262015c=0x92630000,0x92630000=0,0x92630004=0,0x92630008=0,0x92500000=0x92640000,0x92640004=0x92650000,0x92620000=0x92640000
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0x92600000,fn_80293088=0 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x9262015c=0x92630000,0x92630000=0x42c80000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/5 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600004=0x92610000,0x92600008=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1000.0 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_RET=fn_800B6220=0 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92700000/0 PPC_SEEDSTUB=1 PPC_POKE=a1+0xc8=0x92500000,0x803D5260=0x42c80000,0x92500034=0,0x92500038=0,0x9250003c=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
struct Timing { char pad[0x1c]; F32 dt; F32 time; };
struct Kinds { char pad[0x8c]; S32 woody; };
extern Timing lbl_803D525C;           // frame timing
extern Kinds lbl_803D6A08;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_800B6220(void);
void* fn_80293088(const char* name, Vec3f* pos, void*, int, int, int, int, int, int);  // spawn
Vec3f fn_80294D1C(void* obj);         // position
void fn_80294BF0(void* obj);          // remove
void fn_80294CC4(void* obj, Vec3f* p);  // set position
}
struct Entry { GP(char) obj; char pad[0x14]; };
struct EntryList { GP(Entry) data; S32 count; };

static inline int Wrap(int i, int n) {
    while (i < 0) i += n;
    while (i >= n) i -= n;
    return i;
}
static inline int Kind(char* o) { return F(int, F(char*, F(char*, o, 0x80), 0x94), 0xc); }

// Script (cage, timer, index): when there is no cage and the timer has expired, spawn a
// Woody2Cage at the next listed entry within 50 units of the caller (only if the caller or some
// entry is of kind lbl_803D6A08+0x8c). Then fly the cage towards the caller's head (speed 1-8 by
// distance); on arrival remove it and restart the timer 1s from now. Returns (cage, timer, index).
extern "C" void fn_8000F4A0(char* a, void* b) {
    void* cage = PORT_PTR(void, fn_802AB650(a, b));
    float timer = fn_802AB6B8(a, b);
    int index = fn_802AB650(a, b);
    fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    if (!cage) {
        if (lbl_803D525C.time > timer) {
            bool found = Kind(self) == lbl_803D6A08.woody;
            char* l = fn_800B6220();
            if (l) {
                EntryList* list = &F(EntryList, l, 0x4);
                if (list->count > 0) {
                    if (!found) {
                        for (int i = 0; !found && i < list->count; i++)
                            found |= Kind(list->data[Wrap(i, list->count)].obj) == lbl_803D6A08.woody;
                    }
                    if (found) {
                        if (index >= list->count) index = 0;
                        char* e = list->data[Wrap(index, list->count)].obj;
                        index++;
                        Vec3f* ep = F(Vec3f*, e, 0x15c);
                        Vec3f d = F(Vec3f, self, 0x34) - *ep;
                        if (!((d * d).Ref().Sum() > 2500.0f)) {
                            cage = fn_80293088("Woody2Cage", ep, 0, 0, 0, 0, 1, 0, -1);
                        }
                    }
                }
            }
        }
        if (!cage) goto done;
    }
    {
        Vec3f pos = fn_80294D1C(cage);
        Vec3f* pp = &pos;
        Vec3f goal = *F(Vec3f*, self, 0x15c);
        goal.y += F(float, self, 0x14c) * 0.5f;
        Vec3f d = goal - *pp;
        float dist = d.Length();
        if (dist > 2.0f) goal.y += dist * 0.6f;
        float speed = 8.0f;
        if (dist < 4.0f) {
            if (dist < 1.0f) speed = 1.0f;
            else speed = (dist - 1.0f) * 2.3333334922790527f + 1.0f;
        }
        d = goal - *pp;
        d.Normalize();
        d *= speed;
        *pp += d * lbl_803D525C.dt;
        Vec3f r = goal - *pp;
        if ((r * r).Ref().Sum() < 0.0625f) {
            fn_80294BF0(cage);
            cage = 0;
            timer = lbl_803D525C.time + 1.0f;
        } else {
            fn_80294CC4(cage, pp);
        }
    }
done:
    fn_802AB564(a, b, (int)cage);
    fn_802AB5A4(a, b, timer);
    fn_802AB564(a, b, index);
}
