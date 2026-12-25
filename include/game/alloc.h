#ifndef GAME_ALLOC_H
#define GAME_ALLOC_H
// g++ 2.95 lowers new / new[] / delete / delete[] to __builtin_new, __builtin_vec_new,
// __builtin_delete and __builtin_vec_delete. In this game those are Heap_New, Heap_NewArray,
// Heap_Delete and Heap_DeleteArray; config/G2FE78/ldscript.lcf defines the aliases (verified by the
// DOL hash). Plain new/delete expressions can therefore be used directly.
#endif
