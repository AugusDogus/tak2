// ppcdiff-plain: off the stubbed fn_802C539C fills the cell range outputs with float bit patterns (huge loop bounds) and the element count is random; steered 2x3 grid with 3 elements below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_VRET=1 PPC_RETSEQ=fn_802C53FC=0/1/0/0/1/0,fn_802C55E4=0/1/2/3/0/1/2/3/0/1/2/3/0/1/2/3/0/1/2/3
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_VRET=0 PPC_RETSEQ=fn_802C53FC=0/0/0/0/0/0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_802C53FC=0/0/1/0/0/1,fn_802C55E4=3/3/1/1/0/0/2/2/3/3/1/1/0/0/2/2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_RET=fn_801BB95C=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_801BB95C=0x93100000/0 PPC_VRET=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_801BB95C=0x93100000/0x93200000/0 PPC_VRET=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_801BB95C=0x93100000/0x93200000/0x93300000/0 PPC_VRET=1
// ppcdiff-plain: off the stubbed fn_802C539C fills the cell range outputs with float bit patterns (huge loop bounds) and the element count is random; steered 2x3 grid with 3 elements below
#include "port/types.h"
// Grid over the x/z plane: every cell lists the items that touch its rectangle.
struct Rect { F32 x0, y0, x1, y1; };
struct Item {
    char pad[4];
    virtual void Destroy(int);
    virtual Rect GetRect();
    virtual int Overlaps(const Rect& r);  // in a2=4
};
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Count() const { return count; }
    T& Get(int i)
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data[i];
    }
};
struct Cell {
    GP(GP(Item)) items;
    S32 count;
    Cell() {}
    ~Cell() {}
    int Count() const { return count; }
};
struct Grid;
extern "C" {
int fn_802C53FC(Grid*, Rect*);  // in a2=3
void fn_802C539C(Grid*, Rect*, S32*, S32*, S32*, S32*);  // in a2=3 out a3=1 a4=1 a5=1 a6=1
void fn_802C5320(Rect* out, Grid*, int x, int y);   // out a1=4
int fn_802C55E4(Grid*, int x, int y);
void fn_802C5490(Cell*, GP(Item)*, int);
void fn_802C55F4(Cell*, Item*);
void fn_801B77D8(const char*, ...);
}
struct Grid {
    Rect r;
    F32 cell, inv;
    S32 nx, ny;
    GP(Array<GP(Item)>) list; S32 owns;
    S32 maxItems;
    S32 built;
    GP(GP(Item)) refs;
    GP(Cell) cells;             // cell 0: items that lie everywhere
    GP(GP(Cell)) table;
    GP(Cell) common;
    int Cells() const { return ny * nx; }
    Item* At(int i) { return list->Get(i); }
};
// Sorts the items into the cells.
extern "C" int fn_802C497C(Grid* o)
{
    int big = 0;
    S32* counts = PORT_NEW_ARR(S32, o->ny * o->nx);
    if (!counts) return 0;
    int i;
    for (i = 0; i < o->ny * o->nx; i++) counts[i] = 0;
    int total = 0;
    int used = 0;
    for (i = 0; i < o->list->Count(); i++) {
        Rect r = o->list->Get(i)->GetRect();
        if (fn_802C53FC(o, &r)) {
            big++;
            total++;
        } else {
            S32 x0, y0, x1, y1;
            fn_802C539C(o, &r, &x0, &y0, &x1, &y1);
            for (int y = y0; y <= y1; y++) {
                for (int x = x0; x <= x1; x++) {
                    PORT_TEMP0(Rect, c);
                    fn_802C5320(&c, o, x, y);
                    if (o->list->Get(i)->Overlaps(c)) {
                        int k = fn_802C55E4(o, x, y);
                        if (counts[k] == 0) used++;
                        counts[k]++;
                        total++;
                    }
                }
            }
        }
    }
    int size = total * sizeof(GP(Item));
    o->refs = PORT_NEW_ARR(GP(Item), total);
    if (!o->refs) {
        if (counts) delete[] counts;
        return 0;
    }
    int pos = 0;
    o->cells = new Cell[used + 1];
    int bytes = size + (used + 1) * sizeof(Cell);
    if (!o->cells) {
        if (counts) delete[] counts;
        return 0;
    }
    int next = 0;
    o->table = PORT_NEW_ARR(GP(Cell), o->ny * o->nx);
    bytes += o->ny * o->nx * sizeof(GP(Cell));
    if (!o->table) {
        if (counts) delete[] counts;
        return 0;
    }
    int t = 0;
    for (int y = 0; y < o->ny; y++)
        for (int x = 0; x < o->nx; x++) o->table[t++] = 0;
    o->common = &o->cells[next];
    fn_802C5490(&o->cells[next], o->refs + pos, big);
    pos += big;
    next++;
    for (i = 0; i < o->list->Count(); i++) {
        Rect r = o->list->Get(i)->GetRect();
        if (fn_802C53FC(o, &r)) {
            fn_802C55F4(o->common, o->list->Get(i));
            o->maxItems++;
        } else {
            S32 x0, y0, x1, y1;
            fn_802C539C(o, &r, &x0, &y0, &x1, &y1);
            for (int y = y0; y <= y1; y++) {
                for (int x = x0; x <= x1; x++) {
                    PORT_TEMP0(Rect, c);
                    fn_802C5320(&c, o, x, y);
                    if (o->list->Get(i)->Overlaps(c)) {
                        int k = fn_802C55E4(o, x, y);
                        if (o->table[k] == 0) {
                            o->table[k] = &o->cells[next];
                            next++;
                            fn_802C5490(o->table[k], o->refs + pos, counts[k]);
                            pos += counts[k];
                        }
                        fn_802C55F4(o->table[k], o->list->Get(i));
                        int m = o->table[k]->count + o->common->count;
                        if (m > o->maxItems) o->maxItems = m;
                    }
                }
            }
        }
    }
    if (counts) delete[] counts;
    fn_801B77D8("ZoneGrid %dx%d used %d bytes.\n", o->ny, o->nx, bytes);
    o->built = 1;
    return 1;
}
