// port/types.h - the dual-target type layer. READ docs/port/portable_source.md before using it.
//
// Decompiled game code is compiled two ways from the same source:
//   * the MATCHING build (ProDG, g++ 2.95, PowerPC, big-endian, 32-bit pointers): every name below is a plain typedef or a macro that expands to the plain
//     C++ type, so the generated code is byte for byte what it would be without this header;
//   * the HOST build (clang, 64-bit little-endian: macOS, Windows, Linux, iOS, Android) with TAK2_HOST defined: the same names become small wrappers that
//     read and write the game's big-endian guest memory (port/host_types.h).
// Rule of thumb: types that LIVE IN GUEST MEMORY (struct members, globals, arrays) use these names; locals, parameters and return values use plain C++ types.
#ifndef PORT_TYPES_H
#define PORT_TYPES_H

#ifdef TAK2_HOST
#include "port/host_types.h"
#else
// g++ 2.95 has no alias templates and no <stdint.h>: macros and plain typedefs only.
typedef signed char S8;
typedef unsigned char U8;
typedef short S16;
typedef unsigned short U16;
typedef int S32;
typedef unsigned int U32;
typedef float F32;
typedef double F64;
#define GP(T) T*                         // a pointer stored in guest memory
#define PORT_F(T, p, off) (*(T*)((char*)(void*)(p) + (off)))   // typed view of the field at byte offset `off` of the object at p (T: a scalar or a pointer type)
// a function pointer stored at byte offset `off` of the object at p, callable: PORT_FNAT(void, (void*, int), vt, 0xc)(obj, 2)
#define PORT_FNAT(R, args, p, off) ((R (*) args)(*(void**)((char*)(void*)(p) + (off))))
// allocation with the game's allocator (the host build must not use the host heap for game objects); scalar element types only
#define PORT_NEW(T) ((T*)operator new(sizeof(T)))
#define PORT_NEW_ARR(T, n) ((T*)operator new[]((n) * sizeof(T)))
#define PORT_DELETE(p) operator delete(p)
#define PORT_ADDR(p) (p)                         // the guest address of pointer p, as an integer: (int)PORT_ADDR(p)
#define PORT_PTR(T, v) ((T*)(v))               // an integer holding a guest address, as a pointer: (Zone*)PORT_PTR(char, fn_802AB650(a, b))
// an optimisation barrier on a float (keeps g++ from fusing or reordering around it); the identity on the host
static inline float port_opaque(float x) { __asm__("" : "+f"(x)); return x; }
#define PORT_OPAQUE(x) port_opaque(x)
// a temporary that is passed BY ADDRESS to a callee: it must live in guest memory on the host. PORT_TEMP(Vec3f, d)(-x, -y, -z);  PORT_TEMP0(Vec3f, d);
#define PORT_TEMP(T, name) T name
#define PORT_TEMP0(T, name) T name
#define GFN(R, name, args) R (*name) args   // a function pointer stored in guest memory: GFN(void, cb, (int, char*)) cb;
#endif

#endif
