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
int SpatialGrid__IsBoundsInCell(Grid*, Rect*);  // in a2=3
void SpatialGrid__GetCellRange(Grid*, Rect*, S32*, S32*, S32*, S32*);  // in a2=3 out a3=1 a4=1 a5=1 a6=1
int fn_802C5320(Rect* out, Grid*, int x, int y);   // out a1=4
int fn_802C55E4(Grid*, int x, int y);
void SpatialGrid__InitCellList(Cell*, GP(Item)*, int);
void SpatialGrid__AddToCellList(Cell*, Item*);
void DebugPrintf(const char*, ...);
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
        if (SpatialGrid__IsBoundsInCell(o, &r)) {
            big++;
            total++;
        } else {
            S32 x0, y0, x1, y1;
            SpatialGrid__GetCellRange(o, &r, &x0, &y0, &x1, &y1);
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
    SpatialGrid__InitCellList(&o->cells[next], o->refs + pos, big);
    pos += big;
    next++;
    for (i = 0; i < o->list->Count(); i++) {
        Rect r = o->list->Get(i)->GetRect();
        if (SpatialGrid__IsBoundsInCell(o, &r)) {
            SpatialGrid__AddToCellList(o->common, o->list->Get(i));
            o->maxItems++;
        } else {
            S32 x0, y0, x1, y1;
            SpatialGrid__GetCellRange(o, &r, &x0, &y0, &x1, &y1);
            for (int y = y0; y <= y1; y++) {
                for (int x = x0; x <= x1; x++) {
                    PORT_TEMP0(Rect, c);
                    fn_802C5320(&c, o, x, y);
                    if (o->list->Get(i)->Overlaps(c)) {
                        int k = fn_802C55E4(o, x, y);
                        if (o->table[k] == 0) {
                            o->table[k] = &o->cells[next];
                            next++;
                            SpatialGrid__InitCellList(o->table[k], o->refs + pos, counts[k]);
                            pos += counts[k];
                        }
                        SpatialGrid__AddToCellList(o->table[k], o->list->Get(i));
                        int m = o->table[k]->count + o->common->count;
                        if (m > o->maxItems) o->maxItems = m;
                    }
                }
            }
        }
    }
    if (counts) delete[] counts;
    DebugPrintf("ZoneGrid %dx%d used %d bytes.\n", o->ny, o->nx, bytes);
    o->built = 1;
    return 1;
}
