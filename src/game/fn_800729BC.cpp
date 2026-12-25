#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Node { char* obj; char pad4[0x14 - 4]; Node* next; };
struct Actors { char pad[0x14]; Node* head; };
struct V3i { int x, y, z; };
struct ActRec { V3i pos; int key; int f10; V3i v14; int f20; int f24; char b28; char b29; char pad2a[2]; };
extern "C" {
extern Actors* gActorMgr;
extern char* gConsole;
extern char lbl_80353C7C[];
void LoadIdleCallback(void);
unsigned fn_80073EAC(char*);
int fn_802A5D84(int);
char* fn_80072BC8(char*, char*, char*, char*, int, int);
int fn_80073868(char*, char*);
int fn_80074364(char*, char*);
void CmdCon__Print(char*, char*, ...);
}
static inline Node* Next(Node* c)
{
    Actors* a = gActorMgr;
    if (c) return c->next;
    return a->head;
}
// Write the actor records (0x2c each) and the per-actor data blocks into the save buffers.
extern "C" void fn_800729BC(char* o, ActRec* rec, char* data)
{
    int nsaved = 0;
    int nblocks = 0;
    char* cur = 0;
    for (Node* c = Next(0); c; c = Next(c)) {
        LoadIdleCallback();
        char* x = c->obj;
        int dead = 0;
        if (F(int, x, 0x8c) && F(int, x, 0x90) <= 0) dead = 1;
        if (dead) continue;
        unsigned k = fn_80073EAC(x);
        switch (k) {
        case 0:
            if (fn_802A5D84(F(int, x, 0x80))) {
                cur = fn_80072BC8(o, cur, x, data, k, 1);
                nblocks++;
                F(int, data, 0xc) = F(int, x, 0x5d4);
                data = cur;
            }
            if (fn_80073868(o, x)) {
                nsaved++;
                rec->key = F(int, x, 0x108);
                rec->pos = F(V3i, x, 0x34);
                rec->f10 = F(int, x, 0x5d4);
                rec->v14 = F(V3i, x, 0x2c4);
                rec->f20 = F(int, x, 0x600);
                rec->b28 = fn_80074364(o, x);
                rec->f24 = F(int, x, 0x408);
                rec->b29 = F(volatile int, x, 0x644); // full-word load as in the original
                rec++;
                if (F(int, o, 0x50) == 0)
                    CmdCon__Print(gConsole, lbl_80353C7C, x + 0x1b8, F(char*, x, 0x80) + 0xd0, F(int, x, 0x108));
            }
            break;
        case 3:
            {
                int v = F(int, x, 0x1fc);
                F(int, data, 0xc) = v;
                if (v == -1) break;
            }
        case 1:
        case 2:
            cur = fn_80072BC8(o, cur, x, data, k, 1);
            nblocks++;
            data = cur;
            break;
        }
    }
    F(int, F(char*, o, 0x20), 0x30) = nsaved;
    F(int, F(char*, o, 0x20), 0x34) = nblocks;
}
