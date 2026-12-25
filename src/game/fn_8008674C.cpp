// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
extern char lbl_80354E80[];
extern char lbl_8034F310[];
int* fn_801CB550(char*, char*, int, int);
char* fn_800748F8(void*);
char* fn_800805B4(void*);
void fn_8018FAE0(void*, int, int, int (*)(const void*, const void*));
int fn_80086AF4(const void*, const void*);
unsigned long long fn_8019580C(unsigned long long, ...);   // __ashldi3
}
struct Proto { char pad[0x48]; virtual void v0(); virtual void v1(); virtual void Init(void*); };
struct List {
    Proto** data; int count; int cap; int grow; int clearOnFree;
    Proto*& operator[](int i) { return data[i]; }
    int Wrap(int i) const {
        int n = count;
        while (i < 0) i += n;
        if (n <= i) do i -= n; while (i >= n);
        return i;
    }
    Proto*& At(int i) { i = Wrap(i); return (*this)[i]; }
    // Insert; 0 when the grown storage could not be allocated.
    int Insert(int i, Proto* const& v) {
        if (count == cap) {
            int oldSize = count * 4;
            int newSize = (count + grow) * 4;
            Proto** nd = (Proto**)new char[newSize];
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete (char*)data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        Proto** d = data;
        Proto** at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4);
        d[i] = v;
        count++;
        return 1;
    }
    int Add(Proto* const& v) { return Insert(count, v); }
    void Sort(int (*cmp)(const void*, const void*)) { int n = count; if (n) fn_8018FAE0(&At(0), n, 4, cmp); }
};
struct Rec { char* name; int alt; int kind; int padc; unsigned long long worlds; char def[0x20 - 0x18]; int id; char rest[0x68 - 0x24]; };
struct Owner { List* list; int Register(Proto* p) { return list->Add(p); } };
struct LevelInfo { int pad0; int world; };
struct Globals { char pad0[0x3a0]; LevelInfo* info; };
extern "C" Globals* lbl_80404F64;
// Register the prototypes of the definitions present in this world (bit per world), resolving
// their ids by name, then sort them by type; 0 when a prototype could not be created.
extern "C" int fn_8008674C(Owner* o, Rec* recs, unsigned n)
{
    if (n) {
        int w = lbl_80404F64->info->world;
        if (w > 0x33) return 1;
        unsigned long long mask = fn_8019580C(1, w);
        for (unsigned i = 0; i < n; i++) {
            Rec* r = &recs[i];
            if (r->worlds & mask) {
                if (r->name) { int* q; if (r->alt) q = fn_801CB550(lbl_80354E80, r->name, 0, 0); else q = fn_801CB550(lbl_8034F310, r->name, 0, 0); r->id = *q; }
                else r->id = (int)r->name;
                Proto* p = 0;
                switch (r->kind) {
                case 0:
                    p = (Proto*)fn_800748F8(::operator new(0x70));
                    break;
                case 1:
                    p = (Proto*)fn_800805B4(::operator new(0xe4));
                    break;
                }
                if (!p) return 0;
                p->Init(r->def);
                if (!o->Register(p)) return 0;
            }
        }
        o->list->Sort(fn_80086AF4);
    }
    return 1;
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0,0x92500004=0,0x92500008=0,0x9250000c=2,0x92500010=0,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=1,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=1,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=1,a2+0xe4=0x8 PPC_ARGS=a3=3 PPC_RET=fn_8019580C=1,fn_801CB550=0x92700000,fn_800748F8=0x92800000,fn_800805B4=0x92810000 PPC_VRET=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0,0x92500004=0,0x92500008=0,0x9250000c=2,0x92500010=0,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=1,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=1,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=1,a2+0xe4=0x8 PPC_ARGS=a3=3 PPC_RET=fn_8019580C=1,fn_801CB550=0x92700000,fn_800748F8=0,fn_800805B4=0x92810000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0,0x92500004=0,0x92500008=0,0x9250000c=2,0x92500010=0,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=0,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=0,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=0,a2+0xe4=0x8,0x92410004=0x40 PPC_ARGS=a3=2
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0,0x92500004=0,0x92500008=0,0x9250000c=2,0x92500010=0,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=0,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=0,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=0,a2+0xe4=0x8 PPC_ARGS=a3=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0,0x92500004=0,0x92500008=0,0x9250000c=2,0x92500010=0,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=1,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=1,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=1,a2+0xe4=0x8,a2+0x78=0x10,a2+0xe0=0x10,a2+0x14=0x10 PPC_ARGS=a3=3 PPC_RET=fn_8019580C=1,fn_801CB550=0x92700000,fn_800748F8=0x92800000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0x92560000,0x92500004=1,0x92500008=1,0x9250000c=2,0x92500010=1,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=1,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=1,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=1,a2+0xe4=0x8 PPC_ARGS=a3=3 PPC_RET=fn_8019580C=1,fn_801CB550=0x92700000,fn_800748F8=0x92800000,fn_800805B4=0x92810000 PPC_VRET=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0=0x92500000,0x92500000=0x92560000,0x92500004=1,0x92500008=1,0x9250000c=2,0x92500010=0,a2+0=0x92600000,a2+4=0,a2+8=0,a2+0x10=1,a2+0x14=0x8,a2+0x68=0x92601000,a2+0x6c=1,a2+0x70=1,a2+0x78=1,a2+0x7c=0x8,a2+0xd0=0,a2+0xd8=2,a2+0xe0=1,a2+0xe4=0x8 PPC_ARGS=a3=3 PPC_RET=fn_8019580C=1,fn_801BB95C=0,fn_801CB550=0x92700000,fn_800748F8=0x92800000,fn_800805B4=0x92810000 PPC_VRET=0 PPC_SEEDSTUB=1
