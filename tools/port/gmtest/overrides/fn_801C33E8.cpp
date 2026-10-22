#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// PORT: the original `struct V { char pad[4]; virtual Call_pad0(); virtual Call(); }` cannot have the guest
// layout on a 64-bit host (host vptr is 8 bytes and host-owned); the call goes through the guest vtable.
extern "C" void fn_801C33E8(char* p) { char* v = F(char*, p, 0x0); if (v) gvcall<void>(v, /*vptr at*/ 4, /*slot*/ 1); }
