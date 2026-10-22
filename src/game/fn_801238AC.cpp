#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036BF68[];              // vtable of the component
extern char lbl_8036C088[], lbl_8036C070[];     // vtables of its state objects (first one, the other seven)
extern char lbl_8036C058[];              // vtable of its animation-event handlers
extern Pmf lbl_80360944, lbl_8036094C, lbl_80360954, lbl_8036095C, lbl_80360964, lbl_8036096C, lbl_80360974, lbl_8036097C;   // state methods
extern Pmf lbl_80360984, lbl_8036099C, lbl_803609AC;        // event handler methods
extern char lbl_8036098C[], lbl_803609A4[], lbl_803609B4[];   // event names
void fn_80115048(void*, void*, const char*, int);           // in a2=4   register a named member handler on the player
char* fn_80150AD4(char* s, char* owner, U32 arg);           // base component constructor
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
static inline void Handler0(char* s, int off)
{
    F(GP(char), s, off) = lbl_8036C058;
    F(S32, s, off + 4) = 0;
    F(S32, s, off + 8) = 0;
    F(S32, s, off + 0xc) = 0;
}
static inline void Bind(char* s, int off, const Pmf* m, const char* name)
{
    char* owner = F(GP(char), s, 0);
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
    fn_80115048(owner, s + off, name, 0);
}
// Constructor of a player component (s) derived from the fn_80150AD4 base: eight state objects (s+0xf4..s+0x164,
// each a vptr, the component and a member-function pointer) and three animation-event handlers (s+0x174..s+0x194),
// which are then registered on the player by name. Returns s.
extern "C" char* fn_801238AC(char* s, char* owner, U32 arg)
{
    fn_80150AD4(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036BF68;
    State(s, 0xf4, lbl_8036C088, &lbl_80360944);
    State(s, 0x104, lbl_8036C070, &lbl_8036094C);
    State(s, 0x114, lbl_8036C070, &lbl_80360954);
    State(s, 0x124, lbl_8036C070, &lbl_8036095C);
    State(s, 0x134, lbl_8036C070, &lbl_80360964);
    State(s, 0x144, lbl_8036C070, &lbl_8036096C);
    State(s, 0x154, lbl_8036C070, &lbl_80360974);
    State(s, 0x164, lbl_8036C070, &lbl_8036097C);
    Handler0(s, 0x174);
    Handler0(s, 0x184);
    Handler0(s, 0x194);
    Bind(s, 0x174, &lbl_80360984, lbl_8036098C);
    Bind(s, 0x184, &lbl_8036099C, lbl_803609A4);
    Bind(s, 0x194, &lbl_803609AC, lbl_803609B4);
    return s;
}
