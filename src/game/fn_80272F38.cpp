#include "port/types.h"
struct Entry { GP(Entry) next; GP(char) name; U16 kind, flags; char text[0x20]; S32 id; S32 size; };
struct Group { GP(Group) next; S32 id; U16 key, flags; GP(Entry) entries; };
extern "C" {
extern char lbl_803D6D7C[];              // entry pool
extern char lbl_803D6AD4[];              // id counter
extern char lbl_803831C0[];              // ""
extern char lbl_803831C4[];
Group* fn_80273030(int, int);            // find/create group
Entry* fn_801BBBB8(char*);               // pool alloc
void fn_80272D20(void);                  // out of memory
void fn_801BBC00(GP(Entry)*, Entry*);       // append
void fn_80190DEC(char*, const char*);    // strcpy
int fn_802A52FC(char*);                  // next id
void fn_80273898(Entry*, Group*, char*);
}
// Add entry name (kind, flags, text, size) to group (id, key) unless it is there; 0 when out of memory.
extern "C" int fn_80272F38(int id, int key, char* name, unsigned short kind, unsigned short flags,
                           const char* text, int size)
{
    Group* g = fn_80273030(id, key);
    if (!g) return 0;
    for (Entry* e = g->entries; e; e = e->next)
        if (e->name == name) return 1;
    Entry* e = fn_801BBBB8(lbl_803D6D7C);
    if (!e) {
        fn_80272D20();
        return 0;
    }
    fn_801BBC00(&g->entries, e);
    e->name = name;
    e->kind = kind;
    e->flags = flags;
    if (text) fn_80190DEC(e->text, text);
    else e->text[0] = lbl_803831C0[0];
    e->id = fn_802A52FC(lbl_803D6AD4);
    e->size = size;
    fn_80273898(e, g, lbl_803831C4);
    return 1;
}
