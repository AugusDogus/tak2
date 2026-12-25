#ifndef GAME_CHECK_H
#define GAME_CHECK_H
// Compile-time checks of recovered layouts: a wrong size or offset is a compile error.
#define SIZE_CHECK(T, n) typedef char T##_size_check[sizeof(T) == (n) ? 1 : -1]
#define OFFSET_CHECK(T, member, n) typedef char T##_##member##_offset_check[(unsigned)&((T*)0)->member == (n) ? 1 : -1]
#endif
