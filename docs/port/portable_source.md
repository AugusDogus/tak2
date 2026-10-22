# Writing portable decompiled source

Audience: decomp contributors. Goal: every new function compiles **both** ways from the same file and behaves identically:

* the **matching build** (ProDG g++ 2.95, PowerPC, big-endian, 32-bit pointers) - the code generated must stay byte for byte what it was;
* the **host build** (clang, C++17, 64-bit little-endian: macOS, Windows, Linux, iOS, Android) - the function runs *natively inside the live game*, reading and
  writing the game's big-endian guest memory (`runtime/`, `docs/port/hybrid.md`).

Everything below is enforced by tooling: `tools/port/hybrid_scan.py` lists why a function cannot run natively, `tools/port/hybrid_all.sh` scans, generates, builds and
live-verifies every candidate (each host function is compared against the original machine code on the running game before it is enabled).

## The one idea

The type layer in `include/port/types.h`:

| write this (anything that LIVES IN GUEST MEMORY) | matching build | host build |
|---|---|---|
| `S8 U8 S16 U16 S32 U32 F32 F64` | `signed char`, `unsigned char`, `short`, ... `float`, `double` (plain typedefs) | `Be<T>`: same size and alignment, value kept big-endian, implicit conversion to/from `T` |
| `GP(T)` a pointer stored in memory | `T*` | `GPtr<T>`: 32-bit big-endian guest address, `->`, `*`, `[]`, `++`, `+=` and conversion to `T*` work as usual |
| `GFN(R, name, (args))` a function pointer stored in memory | `R (*name)(args)` | `GFnPtr<R(args)>`: a guest address; calling it runs the guest code; assigning a host function registers a trampoline |
| `PORT_F(T, p, off)` the field of type `T` at byte offset `off` | `(*(T*)((char*)p + off))` | the same view through `Be<T>` / `GPtr<T>` |
| `PORT_FNAT(R, (args), p, off)` a function pointer stored at `p + off`, callable | cast of the stored pointer | `GFnPtr` view of the stored address |
| `PORT_NEW(T)`, `PORT_NEW_ARR(T, n)`, `PORT_DELETE(p)` | `operator new` / `new[]` / `delete` of the game's allocator | the game's allocator through the guest (`gm_call`) |

Because the matching-build names are plain typedefs and macros, **the compiler sees exactly the same program** as before; codegen cannot change. Check with
`tools/port/check_quick.sh` (DOL hash and "every Matching unit 100%").

### Rules

1. **Struct members, globals and arrays that live in guest memory use the portable names**; locals, by-value parameters and return values keep plain `int`, `float`...
   (`int i = s->count;` is fine: `s->count` is an `S32`, converting on read).
2. **Pointers to guest scalars use the portable pointee everywhere**: `S32* e`, `F32* f`, `U32* blk` (parameters, locals, return types). A plain `int*` would read
   native-endian bytes on the host. Pointers to bytes (`char*`, `void*`) need no change: single bytes have no byte order.
3. **Pointers stored in structs are `GP(T)`**: `struct Node { GP(Node) next; ... }`. Plain `Node*` as a member is a 64-bit host pointer: wrong size, wrong layout.
4. **Function pointers stored in memory are `GFN(...)`**; to call a function through a stored address use `PORT_FNAT`. Never `typedef void (*F)(); ((F)ptr)()` on guest data.
5. **Globals**: declare with portable types: `extern "C" State lbl_803DAA44[31];`, `extern "C" GP(Node) lbl_803D6EB8[];`, `extern S32 lbl_80405858;`. The host build turns each
   `lbl_XXXXXXXX` into a typed view of that guest address.
6. **No host memory may reach guest code.** The host build checks the obvious cases (`hybrid_scan.py` rejects them with a reason): passing `&local` or a local array to a callee,
   `new`/`delete` expressions (use `PORT_NEW*` / `operator new(...)`; constructors and destructors need the guest allocator and vtables), `(int)ptr` casts of host-derived pointers are
   rewritten to guest addresses automatically. String literals passed to callees are copied into guest scratch memory by the transformer.
7. **No bit-fields, no unions of portable types, no `virtual`** in a function you want native. `virtual` classes keep their real declarations for the matching build; give the host
   build a data-only twin (see "Virtual classes" below). Do not rely on `sizeof(T*) == 4`; write `sizeof(GP(T))`.
8. **No type punning through pointers on guest data** (`*(unsigned*)&f` on a *local* float is fine; on a struct field use the portable member and `PORT_F`).
9. **Keep helpers `static inline` in headers and pass `GP(T)`-holding structs by pointer**, as the headers in `include/game/` now do.
10. Do not add `#include <stdint.h>` etc. to game code: ProDG has no libc headers. The portable names above replace `u32`/`s32`. (The host build adds its own.)

## Before and after

```cpp
// BEFORE: typed-memory class, cannot run natively (reads native-endian)
struct Node { char pad[8]; unsigned short id; char pad2[0x7a]; Node* next; };
extern "C" Node* lbl_803D6EB8[];
extern "C" int fn_80287E8C(int id) {
    for (Node* n = lbl_803D6EB8[0]; n; n = n->next)
        if (n->id == id) return 1;
    return 0;
}

// AFTER: same machine code (100%), runs natively on any host
#include "port/types.h"
struct Node { char pad[8]; U16 id; char pad2[0x7a]; GP(Node) next; };
extern "C" GP(Node) lbl_803D6EB8[];
extern "C" int fn_80287E8C(int id) { ...unchanged body... }
```

```cpp
// BEFORE                                   // AFTER
extern "C" int fn_801B7F1C(int* e) {        extern "C" int fn_801B7F1C(S32* e) {
    if (!e) return -1;                          if (!e) return -1;
    return e[1];                                return e[1];
}                                           }
```

```cpp
// BEFORE: a callback stored in a struct          // AFTER
struct CurNode { void (*onExit)(CurNode*); ... };  struct CurNode { GFN(void, onExit, (CurNode*)); ... };
```

```cpp
// BEFORE (include/game/pool.h)                                 // AFTER
((PoolDtor)PF(void*, vt, 0xc))(n + PF(short, vt, 8), flags);    PORT_FNAT(void, (void*, int), vt, 0xc)(n + PF(short, vt, 8), flags);
```

Old-style `F(T, p, off)` macros defined locally in a unit (`#define F(T, p, off) (*(T*)((char*)(p) + (off)))`) keep working: the host transformer replaces them with a byte-swapping
accessor. For new code prefer `PORT_F`.

## Virtual classes
A class with `virtual` members has a different layout on the host (host vptr, 8 bytes) and cannot be shared as is. Two cases are handled automatically by the transformer:

* **Region-B slot classes** (`#include "game/vtab.h"`: `struct Screen { char pad[8]; VS8(a) virtual void Click(); ... };`). The host twin (`tools/port/gmtest/vtab_twin.py`, `include/game/vtab_host.h`) turns each `virtual` method into an inline call through the GUEST vtable: `gvcall<R>(this, vptr_offset, slot, args...)`. slot = number of virtual declarations before it (a `VSn(x)` counts n); vptr offset = the `char pad[N]` before the first virtual. Rules: only `char pad[N]` data before the first virtual, scalar or pointer return types, no data after the first virtual. Anything else leaves the unit interpreted.
* Other virtual classes (`game/widget.h`, hand-written VCLASS macros) are still matching-only: keep them there, or split the data into a portable struct and call the virtuals through `gvcall` yourself, documenting the slot numbers (see `include/game/widget.h`).

## Locals whose address is passed to a callee
A host stack variable cannot be handed to guest code. The transformer (`tools/port/gmtest/stack_locals.py`) moves function-level locals that appear as `&x` in a call to a game function (and local arrays passed by name) onto the GUEST stack: `GmStackScope` lowers the guest r1 for the duration of the function and the variable becomes a reference into that memory (scalars and pointers as big-endian cells). Declarations inside nested blocks, brace initialisers and similar shapes stay interpreted.

## Things the generator refuses (and why)
By-value struct arguments (the guest ABI passes them by address: `fn_802BB9C0`, `fn_802B39F8`), more than 8 integer or 8 float arguments (stack arguments are not bridged: `fn_801C26E8`), variadic callees, host objects handed to guest code. See `docs/port/bad_overrides.md`.

## What the tools check
* `hybrid_scan.py`: reasons are `typed-memory` (typed pointer/struct access without the portable types), `passes the address of a local`, `new/delete expression`, `void forwarder`,
  `compile-fail`, `external-symbol` (calls an SDK function by its real name), `unresolved-lbl` (a global declared in a header).
* `tak2 --verify-overrides`: runs the host version and the original on the live game from identical snapshots and compares the return value and every byte of RAM (except the dead
  stack). A mismatch disables the function; two matches enable it. Fix the source and rerun.

## Notes for other platforms (what would need work)
* The host layer needs C++17 and `<tuple>`/`<type_traits>` only; no OS APIs. `runtime/src/platform_crash.cpp` (crash backtrace) is POSIX-only; on Windows use
  `SetUnhandledExceptionFilter`. The guest reservation (`guest_mem.cpp`) uses `mmap`; Windows needs `VirtualAlloc`, and **iOS forbids the 56 MB lazy reservation pattern only if
  entitlements are missing** (the reservation itself is ordinary virtual memory).
* Trampolines are table entries dispatched by the interpreter's hook table (no generated code at runtime), so they work on iOS and consoles.
* Everything assumes a 64-bit little-endian host. A 32-bit host would need `GPtr<T>::get()` to return a pointer into a 4 GB window (the design is the same, the base would be 0).
