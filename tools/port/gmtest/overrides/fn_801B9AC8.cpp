#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// PORT: list header members become guest-layout types (4-byte BE pointers / ints).
struct LH { gptr<char> head; gptr<char> tail; be32 pad; be32 count; };
extern "C" {
extern LH lbl_803D40B4;
char* fn_801B92B4();
}
extern "C" char* fn_801B9AC8() {
    char* n = fn_801B92B4();
    if (!n) return 0;
    LH* l = &lbl_803D40B4;
    if (!l->head) {
        l->head = n;
        l->tail = n;
        F(char*, n, 0x24) = 0;
        F(char*, n, 0x20) = 0;
    } else {
        F(char*, n, 0x24) = 0;
        F(char*, n, 0x20) = l->tail;
        F(char*, l->tail, 0x24) = n;
        l->tail = n;
    }
    l->count = l->count + 1;
    return n;
}
